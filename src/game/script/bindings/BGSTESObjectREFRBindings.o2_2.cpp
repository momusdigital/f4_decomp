// Functions of game/script/bindings/BGSTESObjectREFRBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <utility>
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <string.h>
#include <stdlib.h>
#include <cstdint>
#include "shared/BSScriptStackFrame.h"
#include "shared/HandlePolicy.h"
#include "shared/PapyrusVariable.h"
#include "shared/ScriptObjectRef.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "types/BGSImpactDataSet.h"
#include "shared/Container.h"

// @f4 0x141436a90  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_TESForm_0_BGSTESObjectREFRBindings_2 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_TESForm_0_BGSTESObjectREFRBindings_2: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

Item* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_TESForm_0_BGSTESObjectREFRBindings_2(ItemSource* arSelf, ItemCallback apStub, void* p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_TESForm_0_BGSTESObjectREFRBindings_2

// @f4 0x141436b70  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_TESForm_BGSMod {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

Item* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_TESForm_BGSMod(ItemSource* arSelf, ItemCallback apStub, void* p1, void* p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_TESForm_BGSMod

// @f4 0x141436c70  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_GameScript_TESNPC {
struct Variable {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInv {
    void* refr;
    void* extra;
    uint64_t f10;
};

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;
    void GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(RefrOrInv* self);
    uint32_t BSScript_TypeInfo_GetRawType(const Variable* var);
    void** BSScript_Variable_AsObjectReference(const Variable* var);
    uint64_t BSScript_Object_GetHandle(void* obj);
    RefrOrInv* GameScript_RefrOrInventoryObj_ctor_uint64(RefrOrInv* out, uint64_t handle);
    bool GameScript_IsInContainer_RefrOrInventoryObj(const RefrOrInv* self);
    extern Variable BSScript_Variable_QNoneValue_noneVar;
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern void (*atexit_BSScript_Variable_QNoneValue_noneVar_address)();
    int atexit_atonexit(void (*fn)());
    void BSScript_Variable_Assign(Variable* dst, const Variable* src);
    void BSScript_Variable_Cleanup(Variable* var);
}

static __forceinline void ResetToEmpty(Variable& outResult) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar.type) = 0;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }
    Variable temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x141436c70
bool CallStub(
    Variable& arSelf,
    void (*apStub)(void*, uint32_t, RefrOrInv*, void*, bool),
    void* p1,
    bool p2,
    void* apVM,
    uint32_t auiStackID,
    Variable& arRetValue)
{
    bool ok = true;
    RefrOrInv self;
    GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(&self);
    bool valid = (BSScript_TypeInfo_GetRawType(&arSelf) == 1);
    if (valid) {
        void* ptr = *BSScript_Variable_AsObjectReference(&arSelf);
        valid = ptr && BSScript_Object_pHandlePolicy->IsValidHandle(0x40, BSScript_Object_GetHandle(ptr));
    }
    if (valid) {
        void* ptr2 = *BSScript_Variable_AsObjectReference(&arSelf);
        if (ptr2) {
            RefrOrInv tmp;
            self = *GameScript_RefrOrInventoryObj_ctor_uint64(&tmp, BSScript_Object_GetHandle(ptr2));
        }
    }
    if (self.refr || GameScript_IsInContainer_RefrOrInventoryObj(&self)) {
        apStub(apVM, auiStackID, &self, p1, p2);
    } else {
        ok = false;
    }
    ResetToEmpty(arRetValue);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_GameScript_TESNPC

// @f4 0x141436e10  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings_3 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings_3: looks up the item for a context and hands it to a callback with one extra value; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra);

Item* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings_3(ItemSource* arSelf, ItemCallback apStub, void* p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings_3

// @f4 0x141436ef0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction5_StubHandler_CallStub_BSFixedString_float {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* object, void* first, void* second, float third, float fourth, float fifth);

// src: reasoned name (unpacks the object, calls the native function pointer with 5 more arguments, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* p1, void* p2, float p3, float p4, float p5, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (object)
        apStub(apVM, auiStackID, object, p1, p2, p3, p4, p5);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction5_StubHandler_CallStub_BSFixedString_float

// @f4 0x141437020  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction11_StubHandler_CallStub_TESObjectREFR {
struct Variable_141437020 {
    uint64_t type;
    uint64_t raw;
};

extern "C" {
    void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const void* var, void* vm);
    extern Variable_141437020 BSScript_Variable_QNoneValue_noneVar;
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern void (*atexit_BSScript_Variable_QNoneValue_noneVar_address)();
    int atexit_atonexit(void (*fn)());
    void BSScript_Variable_Assign(Variable_141437020* dst, const Variable_141437020* src);
    void BSScript_Variable_Cleanup(Variable_141437020* var);
}

static __forceinline void ResetToEmpty_141437020(Variable_141437020& outResult) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar.type) = 0;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }
    Variable_141437020 temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x141437020
bool CallStub_141437020(
    Variable_141437020& arSelf,
    void (*apStub)(void*, uint32_t, void*, void*, float, float, float, float, float, float, float, float, int32_t, float),
    void* p1,
    float p2,
    float p3,
    float p4,
    float p5,
    float p6,
    float p7,
    float p8,
    float p9,
    int32_t p10,
    float p11,
    void* apVM,
    uint32_t auiStackID,
    Variable_141437020& arRetValue)
{
    bool ok = true;
    void* obj = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(&arSelf, apVM);
    if (obj) {
        apStub(apVM, auiStackID, obj, p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, p11);
    } else {
        ok = false;
    }
    ResetToEmpty_141437020(arRetValue);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction11_StubHandler_CallStub_TESObjectREFR

// @f4 0x1414371b0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction4_StubHandler_CallStub_TESObjectREFR_float_bool {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1414371b0)(void* vm, uint32_t stackID, void* object, void* first, float second, float third, bool fourth);

// src: reasoned name (unpacks the object, calls the native function pointer with 4 more arguments, then resets the result to none)
bool CallNativeFunction_1414371b0(void* arSelf, NativeFunction1414371b0 apStub, void* p1, float p2, float p3, bool p4, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (object)
        apStub(apVM, auiStackID, object, p1, p2, p3, p4);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction4_StubHandler_CallStub_TESObjectREFR_float_bool

// @f4 0x1414372d0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BGSKeyword_0_BGSTESObjectREFRBindings_3 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

Item* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BGSKeyword_0_BGSTESObjectREFRBindings_3(ItemSource* arSelf, ItemCallback apStub, void* p1, void* p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BGSKeyword_0_BGSTESObjectREFRBindings_3

// @f4 0x1414373d0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings {
// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeInfo type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct Context {
    uint64_t field_00;
};

typedef void (*Callback)(void* target, uint32_t index, void* found, void* extra, bool flag);

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern Variable BSScript_Variable_QNoneValue_noneVar;
extern void atexit_BSScript_Variable_QNoneValue_noneVar_address();

void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(Context* context, void* target);
void BSScript_Variable_Assign(Variable* variable, Variable* source);
void BSScript_Variable_Cleanup(Variable* variable);
void atexit_atonexit(void (*function)());

template <class T>
inline void Swap(T& left, T& right)
{
    T temp = left;
    left = right;
    right = temp;
}

// Looks up an entry, calls the callback when found, and returns a default-valued variable through the output.
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings(Context* arSelf, Callback apStub, void* p1, bool p2, void* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool found = true;
    void* entry = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (entry) {
        apStub(apVM, auiStackID, entry, p1, p2);
    } else {
        found = false;
    }
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
        BSScript_Variable_QNoneValue_noneVar.type.value.type = 0;
        BSScript_Variable_QNoneValue_noneVar.data = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    Variable value;
    BSScript_Variable_Assign(&value, &BSScript_Variable_QNoneValue_noneVar);
    Swap(value.type, arRetValue->type);
    Swap(value.data, arRetValue->data);
    BSScript_Variable_Cleanup(&value);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings

// @f4 0x1414374d0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction4_StubHandler_CallStub_TESTopic {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1414374d0)(void* vm, uint32_t stackID, void* object, void* first, void* second, bool third, void* fourth);

// src: reasoned name (unpacks the object, calls the native function pointer with 4 more arguments, then resets the result to none)
bool CallNativeFunction_1414374d0(void* arSelf, NativeFunction1414374d0 apStub, void* p1, void* p2, bool p3, void* p4, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* object = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (object)
        apStub(apVM, auiStackID, object, p1, p2, p3, p4);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction4_StubHandler_CallStub_TESTopic

// @f4 0x1414375f0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_ActorValueInfo_float {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_ActorValueInfo_float: looks up the item for a context and hands it to a callback with a pointer and a float extra; then
// the script result is reset to a copy of the empty value (a static built on first use). Returns false when no item is
// found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, float secondExtra);

Item* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_ActorValueInfo_float(ItemSource* arSelf, ItemCallback apStub, void* p1, float p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_ActorValueInfo_float

// @f4 0x1414376f0  bsscript/bsscriptnativefunctionimpl.inl:112
struct Variable_1414376f0 {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInv_1414376f0 {
    void* refr;
    void* extra;
    uint64_t f10;
};

struct Policy_1414376f0 {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern Policy_1414376f0* BSScript_Object_pHandlePolicy;
    void GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(RefrOrInv_1414376f0* self);
    uint32_t BSScript_TypeInfo_GetRawType(const Variable_1414376f0* var);
    void** BSScript_Variable_AsObjectReference(const Variable_1414376f0* var);
    uint64_t BSScript_Object_GetHandle(void* obj);
    RefrOrInv_1414376f0* GameScript_RefrOrInventoryObj_ctor_uint64(RefrOrInv_1414376f0* out, uint64_t handle);
    bool GameScript_IsInContainer_RefrOrInventoryObj(const RefrOrInv_1414376f0* self);
    extern Variable_1414376f0 BSScript_Variable_QNoneValue_noneVar;
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern void (*atexit_BSScript_Variable_QNoneValue_noneVar_address)();
    int atexit_atonexit(void (*fn)());
    void BSScript_Variable_Assign(Variable_1414376f0* dst, const Variable_1414376f0* src);
    void BSScript_Variable_Cleanup(Variable_1414376f0* var);
}

static __forceinline void ResetToEmpty_1414376f0(Variable_1414376f0& outResult) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar.type) = 0;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }
    Variable_1414376f0 temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x1414376f0
bool CallStub_1414376f0(
    Variable_1414376f0& self,
    void (*fn)(void*, uint32_t, RefrOrInv_1414376f0*, void*),
    void* a1,
    void* vm,
    uint32_t stackId,
    Variable_1414376f0& outResult)
{
    bool ok = true;
    RefrOrInv_1414376f0 obj;
    GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(&obj);
    bool valid = (BSScript_TypeInfo_GetRawType(&self) == 1);
    if (valid) {
        void* ptr = *BSScript_Variable_AsObjectReference(&self);
        valid = ptr && BSScript_Object_pHandlePolicy->IsValidHandle(0x40, BSScript_Object_GetHandle(ptr));
    }
    if (valid) {
        void* ptr2 = *BSScript_Variable_AsObjectReference(&self);
        if (ptr2) {
            RefrOrInv_1414376f0 tmp;
            obj = *GameScript_RefrOrInventoryObj_ctor_uint64(&tmp, BSScript_Object_GetHandle(ptr2));
        }
    }
    if (obj.refr || GameScript_IsInContainer_RefrOrInventoryObj(&obj)) {
        fn(vm, stackId, &obj, a1);
    } else {
        ok = false;
    }
    ResetToEmpty_1414376f0(outResult);
    return ok;
}

// @f4 0x141437880  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_TESForm {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, uint32_t secondExtra);

Item* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_TESForm(ItemSource* arSelf, ItemCallback apStub, void* p1, uint32_t p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_TESForm

// @f4 0x141437980  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_GameScript_RefrOrInventoryObj_bool_BGSTESObjectREFRBindings {
struct Variable_141437980 {
    uint64_t type;
    uint64_t raw;
};
struct RefrOrInv_141437980 {
    void* refr;
    void* extra;
    uint64_t f10;
};

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool IsValidHandle(uint32_t kind, uint64_t handle);
};

extern "C" {
    extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;
    void GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(RefrOrInv_141437980* self);
    uint32_t BSScript_TypeInfo_GetRawType(const Variable_141437980* var);
    void** BSScript_Variable_AsObjectReference(const Variable_141437980* var);
    uint64_t BSScript_Object_GetHandle(void* obj);
    RefrOrInv_141437980* GameScript_RefrOrInventoryObj_ctor_uint64(RefrOrInv_141437980* out, uint64_t handle);
    bool GameScript_IsInContainer_RefrOrInventoryObj(const RefrOrInv_141437980* self);
    extern Variable_141437980 BSScript_Variable_QNoneValue_noneVar;
    extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
    extern void (*atexit_BSScript_Variable_QNoneValue_noneVar_address)();
    int atexit_atonexit(void (*fn)());
    void BSScript_Variable_Assign(Variable_141437980* dst, const Variable_141437980* src);
    void BSScript_Variable_Cleanup(Variable_141437980* var);
}

static __forceinline void ResetToEmpty_141437980(Variable_141437980& outResult) {
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar.type) = 0;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSScript_Variable_QNoneValue_noneVar_address));
    }
    Variable_141437980 temp;
    temp.type = 0;
    *reinterpret_cast<uint32_t*>(&temp.type) = 0;
    temp.raw = 0;
    BSScript_Variable_Assign(&temp, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t t0 = outResult.type;
    outResult.type = temp.type;
    temp.type = t0;
    uint64_t t1 = temp.raw;
    temp.raw = outResult.raw;
    outResult.raw = t1;
    BSScript_Variable_Cleanup(&temp);
}

// Unpacks self, invokes the native member function, and packs its return value into outResult.
// src: PC_PDB_2019 0x141437980
bool CallStub_141437980(
    Variable_141437980& arSelf,
    void (*apStub)(void*, uint32_t, RefrOrInv_141437980*, bool),
    bool p1,
    void* apVM,
    uint32_t auiStackID,
    Variable_141437980& arRetValue)
{
    bool ok = true;
    RefrOrInv_141437980 self;
    GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(&self);
    bool valid = (BSScript_TypeInfo_GetRawType(&arSelf) == 1);
    if (valid) {
        void* ptr = *BSScript_Variable_AsObjectReference(&arSelf);
        valid = ptr && BSScript_Object_pHandlePolicy->IsValidHandle(0x40, BSScript_Object_GetHandle(ptr));
    }
    if (valid) {
        void* ptr2 = *BSScript_Variable_AsObjectReference(&arSelf);
        if (ptr2) {
            RefrOrInv_141437980 tmp;
            self = *GameScript_RefrOrInventoryObj_ctor_uint64(&tmp, BSScript_Object_GetHandle(ptr2));
        }
    }
    if (self.refr || GameScript_IsInContainer_RefrOrInventoryObj(&self)) {
        apStub(apVM, auiStackID, &self, p1);
    } else {
        ok = false;
    }
    ResetToEmpty_141437980(arRetValue);
    return ok;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_GameScript_RefrOrInventoryObj_bool_BGSTESObjectREFRBindings

// @f4 0x141437b20  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra);

Item* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings(ItemSource* arSelf, ItemCallback apStub, bool p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings

// @f4 0x141437c00  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_2 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_2: looks up the item for a context and hands it to a callback with two extra flags; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra, bool secondExtra);

Item* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_2(ItemSource* arSelf, ItemCallback apStub, bool p1, bool p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* item = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, apVM);
    if (item)
        apStub(apVM, auiStackID, item, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_2

// @f4 0x141437e60  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_bool {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_141437e60
{
	TypeInfo_141437e60() {}
	explicit TypeInfo_141437e60(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_141437e60
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_141437e60(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_141437e60(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_141437e60() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_141437e60& operator=(Variable_141437e60&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_141437e60 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_bool(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_141437e60& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_141437e60 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_bool

// @f4 0x141437f20  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BSFixedString {
// The object the native function is bound to.
struct Self_141437f20;
// The native function's one argument; only passed on by reference here.
struct Param_141437f20;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_141437f20;
struct VirtualMachine_141437f20;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_141437f20
{
	TypeInfo_141437f20() {}
	explicit TypeInfo_141437f20(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_141437f20
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_141437f20(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_141437f20(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_141437f20() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_141437f20& operator=(Variable_141437f20&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_141437f20 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BSFixedString(Variable_141437f20& arSelf,
	bool (*apStub)(IVirtualMachine_141437f20*, unsigned int, Self_141437f20*, const Param_141437f20&), const Param_141437f20& p1,
	VirtualMachine_141437f20* apVM, unsigned int auiStackID, Variable_141437f20& arRetValue)
{
	Self_141437f20* pSelf = reinterpret_cast<Self_141437f20*>(BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_141437f20 kResult(apStub(reinterpret_cast<IVirtualMachine_141437f20*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BSFixedString

// @f4 0x141437ff0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_bool_BSFixedString {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

// The virtual machine as the stub handlers receive it; only passed on here.
struct VirtualMachine_141437ff0;

// The native function's two arguments; only passed on here.
struct Param1_141437ff0;
struct Param2_141437ff0;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_141437ff0
{
	TypeInfo_141437ff0() {}
	explicit TypeInfo_141437ff0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_141437ff0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_141437ff0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_141437ff0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_141437ff0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_141437ff0& operator=(Variable_141437ff0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_141437ff0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction2_StubHandler_CallStub_bool_BSFixedString(Variable_14139e0e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, Param1_141437ff0*, Param2_141437ff0*),
	Param1_141437ff0* p1, Param2_141437ff0* p2,
	VirtualMachine_141437ff0* apVM, unsigned int auiStackID, Variable_141437ff0& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_141437ff0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_bool_BSFixedString

// @f4 0x1414387d0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_Actor {
// The object the native function is bound to.
struct Self_1414387d0;
// The native function's one argument; only passed on by reference here.
struct Param_1414387d0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1414387d0;
struct VirtualMachine_1414387d0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1414387d0
{
	TypeInfo_1414387d0() {}
	explicit TypeInfo_1414387d0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1414387d0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1414387d0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1414387d0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1414387d0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1414387d0& operator=(Variable_1414387d0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1414387d0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_Actor(Variable_1414387d0& arSelf,
	bool (*apStub)(IVirtualMachine_1414387d0*, unsigned int, Self_1414387d0*, const Param_1414387d0&), const Param_1414387d0& p1,
	VirtualMachine_1414387d0* apVM, unsigned int auiStackID, Variable_1414387d0& arRetValue)
{
	Self_1414387d0* pSelf = reinterpret_cast<Self_1414387d0*>(BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1414387d0 kResult(apStub(reinterpret_cast<IVirtualMachine_1414387d0*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_Actor

// @f4 0x141438c20  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_BGSKeyword {
// The object the native function is bound to.
struct Self_141438c20;
// The native function's one argument; only passed on by reference here.
struct Param_141438c20;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_141438c20;
struct VirtualMachine_141438c20;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_141438c20
{
	TypeInfo_141438c20() {}
	explicit TypeInfo_141438c20(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_141438c20
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_141438c20(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_141438c20(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_141438c20() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_141438c20& operator=(Variable_141438c20&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_141438c20 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_BGSKeyword(Variable_141438c20& arSelf,
	bool (*apStub)(IVirtualMachine_141438c20*, unsigned int, Self_141438c20*, const Param_141438c20&), const Param_141438c20& p1,
	VirtualMachine_141438c20* apVM, unsigned int auiStackID, Variable_141438c20& arRetValue)
{
	Self_141438c20* pSelf = reinterpret_cast<Self_141438c20*>(BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_141438c20 kResult(apStub(reinterpret_cast<IVirtualMachine_141438c20*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_BGSKeyword

// @f4 0x141439090  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BGSLocationRefType {
// The object the native function is bound to.
struct Self_141439090;
// The native function's one argument; only passed on by reference here.
struct Param_141439090;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_141439090;
struct VirtualMachine_141439090;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_141439090
{
	TypeInfo_141439090() {}
	explicit TypeInfo_141439090(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_141439090
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_141439090(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_141439090(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_141439090() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_141439090& operator=(Variable_141439090&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_141439090 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BGSLocationRefType(Variable_141439090& arSelf,
	bool (*apStub)(IVirtualMachine_141439090*, unsigned int, Self_141439090*, const Param_141439090&), const Param_141439090& p1,
	VirtualMachine_141439090* apVM, unsigned int auiStackID, Variable_141439090& arRetValue)
{
	Self_141439090* pSelf = reinterpret_cast<Self_141439090*>(BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_141439090 kResult(apStub(reinterpret_cast<IVirtualMachine_141439090*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BGSLocationRefType

// @f4 0x1414394a0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_TESForm {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

// The virtual machine as the stub handlers receive it; only passed on here.
struct VirtualMachine_1414394a0;

// The native function's two arguments; only passed on here.
struct Param1_1414394a0;
struct Param2_1414394a0;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1414394a0
{
	TypeInfo_1414394a0() {}
	explicit TypeInfo_1414394a0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1414394a0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1414394a0(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_1414394a0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1414394a0() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1414394a0& operator=(Variable_1414394a0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1414394a0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_TESForm(Variable_14139e0e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, Param1_1414394a0*, Param2_1414394a0*),
	Param1_1414394a0* p1, Param2_1414394a0* p2,
	VirtualMachine_1414394a0* apVM, unsigned int auiStackID, Variable_1414394a0& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1414394a0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_TESForm

// @f4 0x141439570  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_2 {
// The object the native function is bound to.
struct Self_141439570;
// The native function's one argument; only passed on by reference here.
struct Param_141439570;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_141439570;
struct VirtualMachine_141439570;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_141439570
{
	TypeInfo_141439570() {}
	explicit TypeInfo_141439570(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_141439570
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_141439570(int abValue)
	{
		uiValue = 0;
		kType = TypeInfo_141439570(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_141439570() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (kType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_141439570& operator=(Variable_141439570&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_141439570 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_2(Variable_141439570& arSelf,
	bool (*apStub)(IVirtualMachine_141439570*, unsigned int, Self_141439570*, const Param_141439570&), const Param_141439570& p1,
	VirtualMachine_141439570* apVM, unsigned int auiStackID, Variable_141439570& arRetValue)
{
	Self_141439570* pSelf = reinterpret_cast<Self_141439570*>(BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_141439570 kResult(apStub(reinterpret_cast<IVirtualMachine_141439570*>(apVM), auiStackID, pSelf, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_2

// @f4 0x141439f60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSLocationRefType_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BGSLocationRefType_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BGSLocationRefType_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSScrapArrayAllocator_Clear

// @f4 0x141439f90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSComponent_BSScrapArrayAllocator_Clear {
class ScrapHeap;

// src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void BSScrapArrayAllocator_Deallocate(); // frees the block

    ScrapHeap* allocator; // 0x00
    void*      data;      // 0x08
    uint32_t   capacity;  // 0x10
};

// A scrap-heap array.
struct Array_141439f90 : BSScrapArrayAllocator, BSTArrayBase
{
    void BSTArray_BGSComponent_BSScrapArrayAllocator_Clear(bool freeMemory);
};

// Empties the array, freeing the storage when asked.
void Array_141439f90::BSTArray_BGSComponent_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (data)
    {
        if (abFreeMemory)
        {
            BSScrapArrayAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSComponent_BSScrapArrayAllocator_Clear

// @f4 0x141439fc0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_Clear {
struct GameScript_Anonymous_namespace_FadeStatus;  // GameScript::`anonymous_namespace'::FadeStatus

// BSTArray<GameScript::`anonymous_namespace'::FadeStatus, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_FadeStatusArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void GameScript_Anonymous_namespace_FadeStatusArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_Clear

// @f4 0x14143a020  game/script/bindings/BGSTESObjectREFRBindings.cpp:259
extern "C" void ExtraDataList_GetUniqueID(void* self, uint16_t* outWord, uint32_t* outDword);

struct GameScript_UniqueIDCompareFunctor_CompareData_BGSTESObjectREFRBindings_Struct {
    uint64_t unk00;
    uint16_t unk08;
};

extern "C" bool GameScript_UniqueIDCompareFunctor_CompareData_BGSTESObjectREFRBindings(GameScript_UniqueIDCompareFunctor_CompareData_BGSTESObjectREFRBindings_Struct* self, void* arg)
{
    uint16_t local30 = 0;
    uint32_t local38 = 0;
    ExtraDataList_GetUniqueID(*(void**)((uint8_t*)arg + 0x18), &local30, &local38);
    return local30 == self->unk08;
}

// @f4 0x14143a0c0  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_AddItemFunctor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

// A reference, or an object in an inventory; its default constructor clears it.
struct RefrOrInventoryObj
{
    RefrOrInventoryObj() : pObject(0), uiUnk08(0), usUnk0C(0), bUnk0E(false) {}
    void* pObject;
    unsigned int uiUnk08;
    unsigned short usUnk0C;
    bool bUnk0E;
};

namespace
{
class AddItemFunctor : public DelayFunctor
{
public:
    AddItemFunctor() : pUnk20(0) {}
    virtual ~AddItemFunctor();
    virtual void Run(BSScript::Variable& arResult);
    RefrOrInventoryObj kObject;
    void* pUnk20;
};
}

// src: PC_PDB_2019 0x14143a0c0
template class ConcreteDelayFunctorFactory<AddItemFunctor, 19>;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_AddItemFunctor

// @f4 0x14143a170  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_ApplyHavokImpulseFunctor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

namespace
{
class ApplyHavokImpulseFunctor : public DelayFunctor
{
public:
    ApplyHavokImpulseFunctor() : pUnk28(0) {}
    virtual ~ApplyHavokImpulseFunctor();
    virtual void Run(BSScript::Variable& arResult);
    ObjectRefHandle kTarget;
    NiPoint3 kDirection;
    float fMagnitude;
    void* pUnk28;
};
}

// src: PC_PDB_2019 0x14143a170
template class ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, 16>;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_ApplyHavokImpulseFunctor

// @f4 0x14143a210  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_ClearDestructionFunctor {
struct MemoryManager;
struct ClearDestructionFunctor;

struct FunctorDispatch
{
    void (*destroy)(ClearDestructionFunctor* functor, uint32_t flags);
};

extern const FunctorDispatch GameScript_ClearDestructionFunctor_vftable;

struct FunctorReferenceState
{
    long count;
    uint32_t queueFlags;

    FunctorReferenceState() : count(0), queueFlags(0) {}
};

struct ClearDestructionFunctor
{
    const FunctorDispatch* dispatch;
    FunctorReferenceState references;
    uint32_t targetHandle;
    void* scriptContext;

    ClearDestructionFunctor()
        : references()
    {
        dispatch = &GameScript_ClearDestructionFunctor_vftable;
        uint32_t& handle = targetHandle;
        handle = 0;
        scriptContext = 0;
    }
};

struct FunctorPointer
{
    ClearDestructionFunctor* value;

    explicit FunctorPointer(ClearDestructionFunctor* initial) : value(initial)
    {
        if (value)
            _InterlockedIncrement(&value->references.count);
    }

    void TransferTo(FunctorPointer& output)
    {
        ClearDestructionFunctor* previous = output.value;
        if (previous != value)
        {
            output.value = value;
            value = previous;
        }
    }

    ~FunctorPointer()
    {
        ClearDestructionFunctor* old = value;
        if (old && !_InterlockedDecrement(&old->references.count))
            old->dispatch->destroy(old, 1);
    }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void GameScript_ConcreteDelayFunctorFactory_Create_ClearDestructionFunctor(const void* factory, FunctorPointer* apNewObj)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ClearDestructionFunctor), 0, false);
    FunctorPointer temporary(new (storage) ClearDestructionFunctor);
    temporary.TransferTo(*apNewObj);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_ClearDestructionFunctor

// @f4 0x14143a2b0  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_DamageObjectFunctor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// The engine's heap; it lives in a static buffer and is set up on first use.
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

struct BSTSmartPointerIntrusiveRefCount;

// A counted pointer to an object that carries its own count.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* object) : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        T* object = m_pObject;
        if (object && object->DecRef() == 0) {
            delete object;
        }
    }

    void swap(BSTSmartPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* object = m_pObject;
            m_pObject = other.m_pObject;
            other.m_pObject = object;
        }
    }
    void reset(T* object)
    {
        BSTSmartPointer kTemp(object);
        swap(kTemp);
    }

    T* m_pObject;
};

namespace GameScript {

// Something the game runs later on behalf of a script stack; counted and deleted through its virtual destructor.
class __declspec(novtable) DelayFunctor {
public:
    DelayFunctor() : m_uiRefCount(0), m_uiStackID(0) {}
    virtual ~DelayFunctor();

    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&m_uiRefCount); }

    long m_uiRefCount;
    unsigned m_uiStackID;
};

}

// The virtual function table of the functor that damages a reference.  That class lives in an unnamed namespace
// in the game (GameScript, DamageObjectFunctor), so its table is referred to by address here.
extern const void* const GameScript_DamageObjectFunctor_vftable[];

namespace GameScript {

// Stands for the unnamed class's own table: sets it where the compiler would.
class __declspec(novtable) DamageObjectFunctorTable : public DelayFunctor {
public:
    DamageObjectFunctorTable() { *reinterpret_cast<const void* const**>(this) = GameScript_DamageObjectFunctor_vftable; }
};

// A handle to a reference.
struct ObjectRefHandle {
    ObjectRefHandle() : m_uiHandle(0) {}

    uint32_t m_uiHandle;
};

// Holds one reference to the script machine.
struct VMPointer {
    VMPointer() : m_pObject(0) {}

    void* m_pObject;
};

// Damages a reference when it is run.
class __declspec(novtable) DamageObjectFunctor : public DamageObjectFunctorTable {
public:
    DamageObjectFunctor() : m_fDamage(0.0f) {}

    ObjectRefHandle m_hRef;
    float m_fDamage;
    VMPointer m_spVM;
};

// Makes functors of one class when saved ones are loaded.
template <class Functor, int TypeID>
class ConcreteDelayFunctorFactory {
public:
    virtual ~ConcreteDelayFunctorFactory();

    // src: PC_PDB_2019 0x14143a2b0
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
    {
        apNewObj.reset(new Functor);
    }
};

template void ConcreteDelayFunctorFactory<DamageObjectFunctor, 2>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;

}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_DamageObjectFunctor

// @f4 0x14143a350  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_DeleteFunctor_5_Create {
struct MemoryManager;
struct ClearDestructionFunctor;

struct FunctorDispatch
{
    void (*destroy)(ClearDestructionFunctor* functor, uint32_t flags);
};

extern const FunctorDispatch GameScript_DeleteFunctor_vftable;

struct FunctorReferenceState
{
    long count;
    uint32_t queueFlags;

    FunctorReferenceState() : count(0), queueFlags(0) {}
};

struct ClearDestructionFunctor
{
    const FunctorDispatch* dispatch;
    FunctorReferenceState references;
    uint32_t targetHandle;
    void* scriptContext;

    ClearDestructionFunctor()
        : references()
    {
        dispatch = &GameScript_DeleteFunctor_vftable;
        uint32_t& handle = targetHandle;
        handle = 0;
        scriptContext = 0;
    }
};

struct FunctorPointer
{
    ClearDestructionFunctor* value;

    explicit FunctorPointer(ClearDestructionFunctor* initial) : value(initial)
    {
        if (value)
            _InterlockedIncrement(&value->references.count);
    }

    void TransferTo(FunctorPointer& output)
    {
        ClearDestructionFunctor* previous = output.value;
        if (previous != value)
        {
            output.value = value;
            value = previous;
        }
    }

    ~FunctorPointer()
    {
        ClearDestructionFunctor* old = value;
        if (old && !_InterlockedDecrement(&old->references.count))
            old->dispatch->destroy(old, 1);
    }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void GameScript_ConcreteDelayFunctorFactory_GameScript_DeleteFunctor_5_Create(const void* factory, FunctorPointer* apNewObj)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ClearDestructionFunctor), 0, false);
    FunctorPointer temporary(new (storage) ClearDestructionFunctor);
    temporary.TransferTo(*apNewObj);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_DeleteFunctor_5_Create

// @f4 0x14143a3f0  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_DisableFunctor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

// DisableFunctor vtable and the invalid reference handle.
extern const void* GameScript_DisableFunctor_vftable[];
struct ObjectRefHandle {
    uint32_t handle;

    ObjectRefHandle(const ObjectRefHandle& other) : handle(other.handle) {}
};

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

// Virtual interface of a delay functor (slot 0 destroys it).
class DelayFunctor {
public:
    virtual void* DeleteThis(uint32_t auiFlags);
};

struct DelayFunctorBase {
    const void* const* vtable;
    long refCount;
    uint32_t unk0C;
    uint64_t unk10;

    DelayFunctorBase(const void* const* table) : refCount(0), unk0C(0)
    {
        const void* const** slot = &vtable;
        *slot = table;
    }
};

struct DisableFunctor : DelayFunctorBase {
    ObjectRefHandle targetHandle;
    bool fadeOut;
    void* pVM_pPtr;

    DisableFunctor() : DelayFunctorBase(GameScript_DisableFunctor_vftable), targetHandle(BSUntypedPointerHandle_21_5_hNull), fadeOut(false), pVM_pPtr(0) {}
};

struct DelayFunctorPointer {
    DelayFunctorBase* pPtr;

    DelayFunctorPointer(DelayFunctorBase* object) : pPtr(object)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }

    ~DelayFunctorPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->refCount) == 0)
            reinterpret_cast<DelayFunctor*>(pPtr)->DeleteThis(1);
    }

    DelayFunctorPointer& operator=(DelayFunctorBase* object)
    {
        DelayFunctorPointer replacement(object);
        if (pPtr != replacement.pPtr) {
            DelayFunctorBase* previous = pPtr;
            pPtr = replacement.pPtr;
            replacement.pPtr = previous;
        }
        return *this;
    }
};

class DisableFunctorFactory {
public:
    void GameScript_ConcreteDelayFunctorFactory_Create_DisableFunctor(DelayFunctorPointer& apNewObj) const;
};

// Creates a new disable functor and stores it in the given smart pointer.
void DisableFunctorFactory::GameScript_ConcreteDelayFunctorFactory_Create_DisableFunctor(DelayFunctorPointer& apNewObj) const
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(DisableFunctor), 0, false);
    apNewObj = memory ? new (memory) DisableFunctor() : 0;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_DisableFunctor

// @f4 0x14143a490  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_DropObjectFunctor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

namespace
{
class DropObjectFunctor : public DelayFunctor
{
public:
    DropObjectFunctor() : pObject(0) {}
    virtual ~DropObjectFunctor();
    virtual void Run(BSScript::Variable& arResult);
    ObjectRefHandle kTarget;
    void* pUnk18;
    void* pObject;
};
}

// src: PC_PDB_2019 0x14143a490
template class ConcreteDelayFunctorFactory<DropObjectFunctor, 12>;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_DropObjectFunctor

// @f4 0x14143a530  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_DropRefFunctor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

// A reference, or an object in an inventory; its default constructor clears it.
struct RefrOrInventoryObj
{
    RefrOrInventoryObj() : pObject(0), uiUnk08(0), usUnk0C(0), bUnk0E(false) {}
    void* pObject;
    unsigned int uiUnk08;
    unsigned short usUnk0C;
    bool bUnk0E;
};

namespace
{
class DropRefFunctor : public DelayFunctor
{
public:
    DropRefFunctor() {}
    virtual ~DropRefFunctor();
    virtual void Run(BSScript::Variable& arResult);
    RefrOrInventoryObj kObject;
};
}

// src: PC_PDB_2019 0x14143a530
template class ConcreteDelayFunctorFactory<DropRefFunctor, 30>;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_DropRefFunctor

// @f4 0x14143a5d0  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_EnableFunctor_3_Create {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern const void* const GameScript_EnableFunctor_vftable[];

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <typename T, typename RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;

    BSTSmartPointer(T* apObj)
        : pPtr(apObj)
    {
        if (pPtr != 0)
        {
            pPtr->IncRef();
        }
    }

    ~BSTSmartPointer()
    {
        if (pPtr != 0)
        {
            pPtr->DecRef();
        }
    }

    void Swap(BSTSmartPointer& other)
    {
        if (pPtr != other.pPtr)
        {
            T* pTemp = pPtr;
            pPtr = other.pPtr;
            other.pPtr = pTemp;
        }
    }

    BSTSmartPointer& operator=(T* apObj)
    {
        BSTSmartPointer tmp(apObj);
        Swap(tmp);
        return *this;
    }
};

namespace GameScript
{

struct FunctorMemberPtr
{
    void* pObject;

    FunctorMemberPtr()
        : pObject(0)
    {
    }
};

class ObjectRefHandle
{
public:
    uint32_t uiHandle;

    ObjectRefHandle()
        : uiHandle(BSUntypedPointerHandle_21_5_hNull)
    {
    }
};

class DelayFunctor
{
public:
    const void* const* vtable;
    long iRefCount;
    uint32_t uiStackID;

    DelayFunctor()
        : iRefCount(0)
        , uiStackID(0)
    {
        vtable = GameScript_EnableFunctor_vftable;
    }

    void IncRef()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
        {
            typedef void (*DtorFn)(DelayFunctor*, uint32_t);
            reinterpret_cast<DtorFn>(vtable[0])(this, 1);
        }
    }
};

namespace
{

class EnableFunctor : public DelayFunctor
{
public:
    FunctorMemberPtr pUnk10;
    FunctorMemberPtr pUnk18;
    ObjectRefHandle hObject;
    bool bFadeIn;

    EnableFunctor()
        : DelayFunctor()
        , bFadeIn(false)
    {
    }

    static void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
};

}

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const = 0;
};

template <typename TFunctor, int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const;
};

// src: PC_PDB_2019 0x14143a5d0
template <>
void ConcreteDelayFunctorFactory<EnableFunctor, 3>::Create(
    BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const
{
    apNewObj = new EnableFunctor();
}

}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_EnableFunctor_3_Create

// @f4 0x14143a680  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_ForceAddRemoveRagdollFunctor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

namespace
{
class ForceAddRemoveRagdollFunctor : public DelayFunctor
{
public:
    ForceAddRemoveRagdollFunctor() : pUnk18(0), bUnk20(false) {}
    virtual ~ForceAddRemoveRagdollFunctor();
    virtual void Run(BSScript::Variable& arResult);
    ObjectRefHandle kTarget;
    void* pUnk18;
    bool bUnk20;
};
}

// src: PC_PDB_2019 0x14143a680
template class ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, 15>;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_ForceAddRemoveRagdollFunctor

// @f4 0x14143a7e0  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_MoveToNearestNavmeshLocFunctor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern const void* const GameScript_MoveToNearestNavmeshLocFunctor_vftable[];
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool aligned);
}

struct DelayFunctor {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct FunctorSmartPtr {
    DelayFunctor* ptr;

    FunctorSmartPtr(DelayFunctor* p) : ptr(p) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~FunctorSmartPtr() {
        DelayFunctor* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct FunctorObj {
    const void* vftable;
    uint64_t f_8;
    uint64_t f_10;
    uint32_t f_18;
    uint16_t f_1c;
    uint8_t f_1e;
    uint8_t pad_end[0x1];
};

// Allocates and initializes a script functor object and swaps it into the output smart pointer.
// src: PC_PDB_2019 0x14143a7e0
void GameScript_ConcreteDelayFunctorFactory_Create_MoveToNearestNavmeshLocFunctor(void* self, FunctorSmartPtr* apNewObj)
{
    (void)self;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    FunctorObj* obj = static_cast<FunctorObj*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (obj) {
        obj->f_8 = 0;
        obj->f_10 = 0;
        obj->f_18 = 0;
        obj->f_1c = 0;
        obj->f_1e = 0;
        obj->vftable = GameScript_MoveToNearestNavmeshLocFunctor_vftable;
    } else {
        obj = 0;
    }
    FunctorSmartPtr tmp(reinterpret_cast<DelayFunctor*>(obj));
    if (apNewObj->ptr != tmp.ptr) {
        DelayFunctor* old = apNewObj->ptr;
        apNewObj->ptr = tmp.ptr;
        tmp.ptr = old;
    }
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_MoveToNearestNavmeshLocFunctor

// @f4 0x14143a880  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_MoveToOwnEditorLocFunctor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct MoveToEditorLocation;
struct FunctorDispatch
{
    void (*Destroy)(MoveToEditorLocation* functor, uint32_t flags);
};

extern const FunctorDispatch GameScript_MoveToOwnEditorLocFunctor_vftable;

struct MoveToEditorLocation
{
    const FunctorDispatch* dispatch;
    long references;
    uint32_t stackId;
    void* target;
    uint32_t handle;
    uint16_t state;
    bool queued;

    MoveToEditorLocation() throw()
    {
        references = 0;
        stackId = 0;
        target = 0;
        handle = 0;
        state = 0;
        queued = false;
        dispatch = &GameScript_MoveToOwnEditorLocFunctor_vftable;
    }
};

struct FunctorReference
{
    MoveToEditorLocation* pointer;

    explicit FunctorReference(MoveToEditorLocation* functor) : pointer(functor)
    {
        if (pointer)
            _InterlockedIncrement(&pointer->references);
    }

    void Swap(FunctorReference& other)
    {
        MoveToEditorLocation* previous = pointer;
        if (previous != other.pointer)
        {
            pointer = other.pointer;
            other.pointer = previous;
        }
    }

    ~FunctorReference()
    {
        MoveToEditorLocation* functor = pointer;
        if (functor && !_InterlockedDecrement(&functor->references))
            functor->dispatch->Destroy(functor, 1);
    }
};

struct FunctorFactory;

void GameScript_ConcreteDelayFunctorFactory_Create_MoveToOwnEditorLocFunctor(FunctorFactory*, FunctorReference& apNewObj)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(MoveToEditorLocation), 0, false);
    FunctorReference temporary(memory ? new (memory) MoveToEditorLocation : 0);
    apNewObj.Swap(temporary);
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_MoveToOwnEditorLocFunctor

// @f4 0x14143a920  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_NonLatentDeleteFunctor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern const void* const GameScript_NonLatentDeleteFunctor_vftable[];
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool aligned);
}

struct DelayFunctor {
    virtual void Destroy(uint32_t flags) = 0;
    volatile long refCount;
};

struct FunctorSmartPtr {
    DelayFunctor* ptr;

    FunctorSmartPtr(DelayFunctor* p) : ptr(p) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~FunctorSmartPtr() {
        DelayFunctor* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->Destroy(1);
        }
    }
};

struct FunctorObj {
    const void* vftable;
    uint64_t f_8;
    uint32_t f_10;
    uint8_t pad_14[0x4];
    uint64_t f_18;
};

// Allocates and initializes a script functor object and swaps it into the output smart pointer.
// src: PC_PDB_2019 0x14143a920
void CreateFunctor(void* self, FunctorSmartPtr* apNewObj)
{
    (void)self;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    FunctorObj* obj = static_cast<FunctorObj*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false));
    if (obj) {
        obj->f_8 = 0;
        obj->f_10 = 0;
        obj->f_18 = 0;
        obj->vftable = GameScript_NonLatentDeleteFunctor_vftable;
    } else {
        obj = 0;
    }
    FunctorSmartPtr tmp(reinterpret_cast<DelayFunctor*>(obj));
    if (apNewObj->ptr != tmp.ptr) {
        DelayFunctor* old = apNewObj->ptr;
        apNewObj->ptr = tmp.ptr;
        tmp.ptr = old;
    }
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_NonLatentDeleteFunctor

// @f4 0x14143a9c0  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_RemoveComponentFunctor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

// A pointer member whose default constructor clears it.
struct ObjectPointer
{
    ObjectPointer() : pObject(0) {}
    void* pObject;
};

namespace
{
class RemoveComponentFunctor : public DelayFunctor
{
public:
    RemoveComponentFunctor() : pUnk18(0), uiUnk20(0), bUnk24(false) {}
    virtual ~RemoveComponentFunctor();
    virtual void Run(BSScript::Variable& arResult);
    ObjectPointer kUnk10;
    void* pUnk18;
    unsigned int uiUnk20;
    bool bUnk24;
};
}

// src: PC_PDB_2019 0x14143a9c0
template class ConcreteDelayFunctorFactory<RemoveComponentFunctor, 29>;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_RemoveComponentFunctor

// @f4 0x14143aa60  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_RemoveItemFunctor {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern const void* const GameScript_RemoveItemFunctor_vftable[];

extern void MemoryManager_UpdateInitState(char* buffer, uint32_t* initFence);
extern void* MemoryManager_Allocate(char* buffer, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <typename T, typename RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;

    BSTSmartPointer(T* apObj)
        : pPtr(apObj)
    {
        if (pPtr != 0)
        {
            pPtr->IncRef();
        }
    }

    ~BSTSmartPointer()
    {
        if (pPtr != 0)
        {
            pPtr->DecRef();
        }
    }

    void Swap(BSTSmartPointer& other)
    {
        if (pPtr != other.pPtr)
        {
            T* pTemp = pPtr;
            pPtr = other.pPtr;
            other.pPtr = pTemp;
        }
    }

    BSTSmartPointer& operator=(T* apObj)
    {
        BSTSmartPointer tmp(apObj);
        Swap(tmp);
        return *this;
    }
};

namespace GameScript
{

struct FunctorMemberPtr
{
    void* pObject;

    FunctorMemberPtr()
        : pObject(0)
    {
    }
};

class ActorHandle
{
public:
    uint32_t uiHandle;

    ActorHandle()
        : uiHandle(0)
    {
    }
};

class DelayFunctor
{
public:
    const void* const* vtable;
    long iRefCount;
    uint32_t uiPad0C;

    DelayFunctor()
        : iRefCount(0)
        , uiPad0C(0)
    {
        vtable = GameScript_RemoveItemFunctor_vftable;
    }

    void IncRef()
    {
        _InterlockedIncrement(&iRefCount);
    }

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
        {
            typedef void (*DtorFn)(DelayFunctor*, uint32_t);
            reinterpret_cast<DtorFn>(vtable[0])(this, 1);
        }
    }
};

namespace
{

class RemoveItemFunctor : public DelayFunctor
{
public:
    FunctorMemberPtr pSourceRef;
    FunctorMemberPtr pItem;
    FunctorMemberPtr pOtherContainer;
    ActorHandle hOtherContainer;

    RemoveItemFunctor()
        : DelayFunctor()
    {
    }

    static void* operator new(size_t size)
    {
        return AllocateMemory(size);
    }
};

}

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const = 0;
};

template <typename TFunctor, int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const;
};

// src: PC_PDB_2019 0x14143aa60
template <>
void ConcreteDelayFunctorFactory<RemoveItemFunctor, 23>::Create(
    BSTSmartPointer<DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) const
{
    apNewObj = new RemoveItemFunctor();
}

}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_RemoveItemFunctor

// @f4 0x14143ab00  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_ResetFunctor_17_Create {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// The engine's heap; it lives in a static buffer and is set up on first use.
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* initFence);
};

struct BSTSmartPointerIntrusiveRefCount;

// A counted pointer to an object that carries its own count.
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* object) : m_pObject(object)
    {
        if (m_pObject) {
            m_pObject->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        T* object = m_pObject;
        if (object && object->DecRef() == 0) {
            delete object;
        }
    }

    void swap(BSTSmartPointer& other)
    {
        if (m_pObject != other.m_pObject) {
            T* object = m_pObject;
            m_pObject = other.m_pObject;
            other.m_pObject = object;
        }
    }
    void reset(T* object)
    {
        BSTSmartPointer kTemp(object);
        swap(kTemp);
    }

    T* m_pObject;
};

namespace GameScript {

// Something the game runs later on behalf of a script stack; counted and deleted through its virtual destructor.
class __declspec(novtable) DelayFunctor {
public:
    DelayFunctor() : m_uiRefCount(0), m_uiStackID(0) {}
    virtual ~DelayFunctor();

    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }

    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&m_uiRefCount); }

    long m_uiRefCount;
    unsigned m_uiStackID;
};

}

// The virtual function table of the functor that damages a reference.  That class lives in an unnamed namespace
// in the game (GameScript, DamageObjectFunctor), so its table is referred to by address here.
extern const void* const GameScript_ResetFunctor_vftable[];

namespace GameScript {

// Stands for the unnamed class's own table: sets it where the compiler would.
class __declspec(novtable) DamageObjectFunctorTable : public DelayFunctor {
public:
    DamageObjectFunctorTable() { *reinterpret_cast<const void* const**>(this) = GameScript_ResetFunctor_vftable; }
};

// A handle to a reference.
struct ObjectRefHandle {
    ObjectRefHandle() : m_uiHandle(0) {}

    uint32_t m_uiHandle;
};

// Holds one reference to the script machine.
struct VMPointer {
    VMPointer() : m_pObject(0) {}

    void* m_pObject;
};

// Damages a reference when it is run.
class __declspec(novtable) DamageObjectFunctor : public DamageObjectFunctorTable {
public:
    DamageObjectFunctor() : m_fDamage(0.0f) {}

    ObjectRefHandle m_hRef;
    float m_fDamage;
    VMPointer m_spVM;
};

// Makes functors of one class when saved ones are loaded.
template <class Functor, int TypeID>
class ConcreteDelayFunctorFactory {
public:
    virtual ~ConcreteDelayFunctorFactory();

    // src: PC_PDB_2019 0x14143ab00
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
    {
        apNewObj.reset(new Functor);
    }
};

template void ConcreteDelayFunctorFactory<DamageObjectFunctor, 17>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;

}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GameScript_ResetFunctor_17_Create

// @f4 0x14143ac50  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_SetMotionTypeFunctor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

namespace
{
class SetMotionTypeFunctor : public DelayFunctor
{
public:
    SetMotionTypeFunctor() : iMotionType(0xFFFF), pUnk18(0), bUnk20(false) {}
    virtual ~SetMotionTypeFunctor();
    virtual void Run(BSScript::Variable& arResult);
    ObjectRefHandle kTarget;
    int iMotionType;
    void* pUnk18;
    bool bUnk20;
};
}

// src: PC_PDB_2019 0x14143ac50
template class ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8>;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_SetMotionTypeFunctor

// @f4 0x14143adb0  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_SetScaleFunctor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState (protected static in the game)
void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apInitState);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->iRefCount); }
    template <class T> static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject = 0) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { if (pObject) RefManager::Release(pObject); }
    BSTSmartPointer& operator=(T* apObject)
    {
        BSTSmartPointer kTemp(apObject);
        if (pObject != kTemp.pObject)
        {
            T* pOld = pObject;
            pObject = kTemp.pObject;
            kTemp.pObject = pOld;
        }
        return *this;
    }
    T* pObject;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}
    long iRefCount;
};

// A reference handle; its default constructor clears it.
struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

namespace BSScript { class Variable; }

namespace GameScript
{
class DelayFunctor : public BSIntrusiveRefCounted
{
public:
    DelayFunctor() : uiStackID(0) {}
    virtual ~DelayFunctor();
    virtual void Run(BSScript::Variable& arResult) = 0;
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
    unsigned int uiStackID;
};

class DelayFunctorFactory
{
public:
    virtual ~DelayFunctorFactory();
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const = 0;
};

template <class T, unsigned int ID>
class ConcreteDelayFunctorFactory : public DelayFunctorFactory
{
public:
    virtual void Create(BSTSmartPointer<DelayFunctor>& apNewObj) const;
};

template <class T, unsigned int ID>
void ConcreteDelayFunctorFactory<T, ID>::Create(BSTSmartPointer<DelayFunctor>& apNewObj) const
{
    apNewObj = new T();
}

namespace
{
class SetScaleFunctor : public DelayFunctor
{
public:
    SetScaleFunctor() : fScale(1.0f), pUnk18(0) {}
    virtual ~SetScaleFunctor();
    virtual void Run(BSScript::Variable& arResult);
    ObjectRefHandle kTarget;
    float fScale;
    void* pUnk18;
};
}

// src: PC_PDB_2019 0x14143adb0
template class ConcreteDelayFunctorFactory<SetScaleFunctor, 11>;
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_SetScaleFunctor

// @f4 0x14143ae50  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_WaitFor3DFunctor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern void* GameScript_WaitFor3DFunctor_vftable[];

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);

public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

namespace GameScript {

class DelayFunctor {
public:
    virtual ~DelayFunctor() {}

    long uiRefCount;
    unsigned int uiStackID;
};

struct BSPointerHandle {
    unsigned int uiHandle;
    BSPointerHandle() {}
    BSPointerHandle& operator=(unsigned int auiVal) {
        uiHandle = auiVal;
        return *this;
    }
};

struct BSIntrusiveRefCounted {
    long uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};
struct DelayFunctorLayout {
    void* pVftable;
    BSIntrusiveRefCounted kRef;
    unsigned int uiStackID;

    DelayFunctorLayout() : kRef(), uiStackID(0) {}
};

struct WaitFor3DFunctorLayout : public DelayFunctorLayout {
    BSPointerHandle kHandle;
    unsigned int uiPad14;
    void* pTarget;
    bool bFlag;
    char cPad21[7];

    static void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    WaitFor3DFunctorLayout()
        : DelayFunctorLayout() {
        pVftable = GameScript_WaitFor3DFunctor_vftable;
        kHandle = BSUntypedPointerHandle_21_5_hNull;
        pTarget = 0;
        bFlag = false;
    }
};

} // namespace GameScript

struct BSTSmartPointerIntrusiveRefCount {
    static void IncRef(GameScript::DelayFunctor* apPtr) {
        _InterlockedIncrement(&apPtr->uiRefCount);
    }
    static void DecRef(GameScript::DelayFunctor* apPtr) {
        if (_InterlockedDecrement(&apPtr->uiRefCount) == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    BSTSmartPointer(T* apPtr) : pPtr(apPtr) {
        if (pPtr) {
            RefCount::IncRef(pPtr);
        }
    }

    ~BSTSmartPointer() {
        if (pPtr) {
            RefCount::DecRef(pPtr);
        }
    }

    void Assign(T* apNew) {
        BSTSmartPointer temp(apNew);
        if (pPtr != temp.pPtr) {
            T* pOld = pPtr;
            pPtr = temp.pPtr;
            temp.pPtr = pOld;
        }
    }
};

// src: PC_PDB_2019 0x14143ae50
void GameScript_ConcreteDelayFunctorFactory_Create_WaitFor3DFunctor(
    const void* apFactory,
    BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) {
    (void)apFactory;
    GameScript::WaitFor3DFunctorLayout* pObj =
        new GameScript::WaitFor3DFunctorLayout();
    apNewObj.Assign(reinterpret_cast<GameScript::DelayFunctor*>(pObj));
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_WaitFor3DFunctor

// @f4 0x14143aef0  game/script/BGSGameScriptDelayFunctor.h:136
namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_WaitForResourceRecalcFunctor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern void* GameScript_WaitForResourceRecalcFunctor_vftable[];

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);

public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

namespace GameScript {

class DelayFunctor {
public:
    virtual ~DelayFunctor() {}

    long uiRefCount;
    unsigned int uiStackID;
};

struct BSPointerHandle {
    unsigned int uiHandle;
    BSPointerHandle() {}
    BSPointerHandle& operator=(unsigned int auiVal) {
        uiHandle = auiVal;
        return *this;
    }
};

struct BSIntrusiveRefCounted {
    long uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};
struct DelayFunctorLayout {
    void* pVftable;
    BSIntrusiveRefCounted kRef;
    unsigned int uiStackID;

    DelayFunctorLayout() : kRef(), uiStackID(0) {}
};

struct WaitForResourceRecalcFunctorLayout : public DelayFunctorLayout {
    BSPointerHandle kHandle;
    unsigned int uiPad14;
    void* pTarget;
    bool bFlag;
    char cPad21[7];

    static void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    WaitForResourceRecalcFunctorLayout()
        : DelayFunctorLayout() {
        pVftable = GameScript_WaitForResourceRecalcFunctor_vftable;
        kHandle = BSUntypedPointerHandle_21_5_hNull;
        pTarget = 0;
        bFlag = false;
    }
};

} // namespace GameScript

struct BSTSmartPointerIntrusiveRefCount {
    static void IncRef(GameScript::DelayFunctor* apPtr) {
        _InterlockedIncrement(&apPtr->uiRefCount);
    }
    static void DecRef(GameScript::DelayFunctor* apPtr) {
        if (_InterlockedDecrement(&apPtr->uiRefCount) == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    BSTSmartPointer(T* apPtr) : pPtr(apPtr) {
        if (pPtr) {
            RefCount::IncRef(pPtr);
        }
    }

    ~BSTSmartPointer() {
        if (pPtr) {
            RefCount::DecRef(pPtr);
        }
    }

    void Assign(T* apNew) {
        BSTSmartPointer temp(apNew);
        if (pPtr != temp.pPtr) {
            T* pOld = pPtr;
            pPtr = temp.pPtr;
            temp.pPtr = pOld;
        }
    }
};

// src: PC_PDB_2019 0x14143aef0
void GameScript_ConcreteDelayFunctorFactory_Create_WaitForResourceRecalcFunctor(
    const void* apFactory,
    BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& apNewObj) {
    (void)apFactory;
    GameScript::WaitForResourceRecalcFunctorLayout* pObj =
        new GameScript::WaitForResourceRecalcFunctorLayout();
    apNewObj.Assign(reinterpret_cast<GameScript::DelayFunctor*>(pObj));
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_Create_WaitForResourceRecalcFunctor

// @f4 0x14143af90  bsscript/bsscripttypetraitsobject.inl:349
namespace ns_BSScript_TypeTraits_BGSEncounterZone_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue_BGSEncounterZone(void* apThis);

void* BSScript_TypeTraits_BGSEncounterZone_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_BGSEncounterZone(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_BGSEncounterZone_CreateVarFromValue

// @f4 0x14143afb0  bsscript/bsscripttypetraitsobject.inl:349
void BSScript_Internal_CreateVarFromValue_BGSLocationRefType(void* apThis);

void* BSScript_TypeTraits_BGSLocationRefType_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_BGSLocationRefType(apThis);
	return apThis;
}

// @f4 0x14143afd0  bsscript/bsscripttypetraitsobject.inl:349
void BSScript_Internal_CreateVarFromValue_BGSScene(void* apThis);

void* BSScript_TypeTraits_BGSScene_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_BGSScene(apThis);
	return apThis;
}

// @f4 0x14143aff0  bsscript/bsscripttypetraitsobject.inl:349
void BSScript_Internal_CreateVarFromValue_BGSVoiceType(void* apThis);

void* BSScript_TypeTraits_BGSVoiceType_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_BGSVoiceType(apThis);
	return apThis;
}

// @f4 0x14143b010  bsscript/bsscripttypetraitsobject.inl:349
namespace ns_BSScript_TypeTraits_TESKey_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue_TESKey(void* apThis);

void* BSScript_TypeTraits_TESKey_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESKey(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_TESKey_CreateVarFromValue

// @f4 0x14143b030  bsscript/bsscripttypetraitsobject.inl:349
void BSScript_Internal_CreateVarFromValue_TESObjectCELL(void* apThis);

void* BSScript_TypeTraits_TESObjectCELL_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESObjectCELL(apThis);
	return apThis;
}

// @f4 0x14143b050  bsscript/bsscripttypetraitsobject.inl:349
namespace ns_BSScript_TypeTraits_TESWorldSpace_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue_TESWorldSpace(void* apThis);

void* BSScript_TypeTraits_TESWorldSpace_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESWorldSpace(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_TESWorldSpace_CreateVarFromValue

// @f4 0x14143b070  bsscript/bsscripttypetraitsarray.inl:56
void BSScript_Variable_Assign(void*);
void BSScript_Variable_Cleanup(void*);

void* BSScript_TypeTraits_BSScript_ArrayWrapper_float_CreateVarFromValue(void* apArg1, void* apArg2)
{
    *(void**)apArg1 = nullptr;
    *(int*)apArg1 = 0;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    BSScript_Variable_Assign(apArg1);
    BSScript_Variable_Cleanup(apArg2);
    return apArg1;
}

// @f4 0x14143b0b0  bsscript/bsscripttypetraitsarray.inl:56
namespace ns_BSScript_TypeTraits_CreateVarFromValue_BGSLocationRefType {
void BSScript_Variable_Assign(void*);
void BSScript_Variable_Cleanup(void*);

void* BSScript_TypeTraits_CreateVarFromValue_BGSLocationRefType(void* apArg1, void* akValue)
{
    *(void**)apArg1 = nullptr;
    *(int*)apArg1 = 0;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    BSScript_Variable_Assign(apArg1);
    BSScript_Variable_Cleanup(akValue);
    return apArg1;
}
}   // namespace ns_BSScript_TypeTraits_CreateVarFromValue_BGSLocationRefType

// @f4 0x14143b0f0  bsscript/bsscripttypetraitsarray.inl:56
namespace ns_BSScript_TypeTraits_CreateVarFromValue_TESObjectREFR {
void BSScript_Variable_Assign(void*);
void BSScript_Variable_Cleanup(void*);

void* BSScript_TypeTraits_CreateVarFromValue_TESObjectREFR(void* apArg1, void* akValue)
{
    *(void**)apArg1 = nullptr;
    *(int*)apArg1 = 0;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    BSScript_Variable_Assign(apArg1);
    BSScript_Variable_Cleanup(akValue);
    return apArg1;
}
}   // namespace ns_BSScript_TypeTraits_CreateVarFromValue_TESObjectREFR

// @f4 0x14143b130  bscore/bstsingleton.h:225
extern "C" {
    void BSTScatterTableKernel_NoOpFunctor_AnimationCallbacks();
    void BSTScatterTableBase_KillTable_AnimationCallbacks(void* param_rcx, void* param_rdx, uint8_t param_r8b);
    extern uint64_t BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;
}

void BSTSingletonSDMOpStaticBuffer_GameScript_AnimCallbackMgr_Destroy(void* apPtr)
{
    void* param_rdx = BSTScatterTableKernel_NoOpFunctor_AnimationCallbacks;
    void* param_rcx_adj = (void*)((uint8_t*)apPtr + 0x18);
    uint8_t param_r8b = 1;

    BSTScatterTableBase_KillTable_AnimationCallbacks(param_rcx_adj, param_rdx, param_r8b);
    BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr = 0;
}

// @f4 0x14143b180  bscore/BSTArray.inl:1452
namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_DestructItems

// @f4 0x14143b190  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSImpactDataSet_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x68)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x68u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x68u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSImpactDataSet_ExtractFromVariable

// @f4 0x14143b250  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSSoundOutput_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x87)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x87u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x87u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSSoundOutput_ExtractFromVariable

// @f4 0x14143b310  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSMod_Attachment_Mod_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x90)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x90u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x90u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSMod_Attachment_Mod_ExtractFromVariable

// @f4 0x14143b3d0  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_TESTopic_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x4e)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x4eu, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x4eu, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESTopic_ExtractFromVariable

// @f4 0x14143b490  bsscript/bsscripttypetraitsobject.inl:402
namespace ns_BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSTESObjectREFRBindings {
struct IObjectHandlePolicy {
    virtual bool Unk00();
    virtual bool Accept(int id, void* data);
    virtual bool Unk10();
    virtual bool Attach(void* data);
    virtual bool Unk20();
    virtual bool Unk28();
    virtual bool Unk30();
    virtual bool Unk38();
    virtual bool Unk40();
    virtual bool Unk48();
    virtual bool Unk50();
    virtual bool Unk58();
    virtual void* Commit(int id, void* data);
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;
extern int BSScript_TypeInfo_GetRawType(void* self);
extern void** BSScript_Variable_AsObjectReference(void* self);
extern void* BSScript_Object_GetHandle(void* self);

void* BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSTESObjectREFRBindings(void* akVar)
{
    bool ok = BSScript_TypeInfo_GetRawType(akVar) == 1;
    if (!ok)
        goto done;
    {
        void* data = *BSScript_Variable_AsObjectReference(akVar);
        if (!ok || !data)
            goto done;
        if (!BSScript_Object_pHandlePolicy->Accept(0x62, BSScript_Object_GetHandle(data)))
            goto fail;
        void* again = *BSScript_Variable_AsObjectReference(akVar);
        if (!again)
            goto fail;
        void* handle = BSScript_Object_GetHandle(again);
        if (BSScript_Object_pHandlePolicy->Attach(handle))
            return BSScript_Object_pHandlePolicy->Commit(0x62, handle);
    }
fail:
    return 0;
done:
    return 0;
}
}   // namespace ns_BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSTESObjectREFRBindings

// @f4 0x14143b550  bsscript/bsscripttypetraitsobject.inl:402
namespace ns_BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSTESObjectREFRBindings {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x4)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x4u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x4u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSTESObjectREFRBindings

// @f4 0x14143b610  bsscript/bsscripttypetraitsobject.inl:402
namespace ns_BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSTESObjectREFRBindings {
// BSScript::TypeTraits<TESForm const *>::ExtractFromVariable  // src: PDB 1.10.155
struct Variable
{
    unsigned __int64 typeInfo;
};

struct BSScriptObject
{
};

struct ObjectReference
{
    BSScriptObject* pPtr;
};

extern unsigned __int64 BSScript_Object_pHandlePolicy;

// BSScript::TypeInfo::GetRawType  // src: PDB 1.10.155
extern int BSScript_TypeInfo_GetRawType(const void* aTypeInfo);

// BSScript::Variable::AsObjectReference  // src: PDB 1.10.155
extern ObjectReference* BSScript_Variable_AsObjectReference(Variable* aVar);

// BSScript::Object::GetHandle  // src: PDB 1.10.155
extern unsigned __int64 BSScript_Object_GetHandle(BSScriptObject* aObject);

// BSScript::IObjectHandlePolicy  // src: PDB 1.10.155
struct IObjectHandlePolicyVtbl
{
    void* unk00;
    bool (*HandleIsType)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x08
    void* unk10;
    bool (*IsHandleLoaded)(void* aPolicy, unsigned __int64 aHandle);  // +0x18
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    const void* (*GetObjectForHandle)(void* aPolicy, unsigned int aType, unsigned __int64 aHandle);  // +0x60
};

const void* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSTESObjectREFRBindings(Variable* akVar, void* arVM)
{
    const void* result = nullptr;
    bool isObject = BSScript_TypeInfo_GetRawType(&akVar->typeInfo) == 1;
    if (isObject & isObject)
    {
        BSScriptObject* object = BSScript_Variable_AsObjectReference(akVar)->pPtr;
        if (object != nullptr)
        {
            IObjectHandlePolicyVtbl* vtable = *(IObjectHandlePolicyVtbl**)BSScript_Object_pHandlePolicy;
            unsigned __int64 handle = BSScript_Object_GetHandle(object);
            if (vtable->HandleIsType((void*)BSScript_Object_pHandlePolicy, 0, handle))
            {
                object = BSScript_Variable_AsObjectReference(akVar)->pPtr;
                if (object != nullptr)
                {
                    handle = BSScript_Object_GetHandle(object);
                    if (((IObjectHandlePolicyVtbl*)*(unsigned __int64*)BSScript_Object_pHandlePolicy)
                            ->IsHandleLoaded((void*)BSScript_Object_pHandlePolicy, handle))
                    {
                        result = ((IObjectHandlePolicyVtbl*)*(unsigned __int64*)BSScript_Object_pHandlePolicy)
                                     ->GetObjectForHandle((void*)BSScript_Object_pHandlePolicy, 0, handle);
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSTESObjectREFRBindings

// @f4 0x14143b6d0  game/script/BGSGameScriptInventoryObj.h:146
namespace ns_BSScript_TypeTraits_GameScript_FormOrInventoryObj_ExtractFromVariable {
struct BSTSmartPointerIntrusiveRefCount {};

template<class T, class U>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace GameScript {
class FormOrInventoryObj {
public:
    FormOrInventoryObj();
    FormOrInventoryObj(unsigned __int64 handle);
    void* pFormOrContainer;
    unsigned short usUniqueID;
};
}

namespace BSScript {

class Object {
public:
    unsigned __int64 GetHandle() const;
};

class TypeInfo {
public:
    enum RawType { ObjectType = 1 };
    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;
};

class IVirtualMachine;

static __forceinline bool IsObjectType(const Variable& var)
{
    return var.VarType.GetRawType() == TypeInfo::ObjectType;
}

template<class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& aVar, IVirtualMachine& arVM);
};

struct HandlePolicy {
    void** vftable;
};

}

extern "C" unsigned __int64 BSScript_Object_pHandlePolicy;

// src: PC_PDB_2019 0x14143b6d0
GameScript::FormOrInventoryObj BSScript::TypeTraits<GameScript::FormOrInventoryObj>::ExtractFromVariable(BSScript::Variable const& aVar, BSScript::IVirtualMachine& arVM)
{
    GameScript::FormOrInventoryObj result;
    bool isObject = IsObjectType(aVar);
    if (isObject & isObject) {
        BSScript::Object* object = aVar.AsObjectReference().ptr;
        if (object) {
            BSScript::HandlePolicy* policy = (BSScript::HandlePolicy*)BSScript_Object_pHandlePolicy;
            void** vtable = policy->vftable;
            unsigned __int64 handle = object->GetHandle();
            typedef bool (__fastcall *HandleIsTypeFn)(BSScript::HandlePolicy*, unsigned int, unsigned __int64);
            bool valid = ((HandleIsTypeFn)vtable[1])((BSScript::HandlePolicy*)BSScript_Object_pHandlePolicy, 0, handle);
            if (valid) {
                object = aVar.AsObjectReference().ptr;
                if (object) {
                    unsigned __int64 objectHandle = object->GetHandle();
                    result = GameScript::FormOrInventoryObj(objectHandle);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_GameScript_FormOrInventoryObj_ExtractFromVariable

// @f4 0x14143b780  game/script/BGSGameScriptInventoryObj.h:214
namespace ns_BSScript_TypeTraits_GameScript_RefrOrInventoryObj_ExtractFromVariable {
struct VMRefHandle
{
    uint64_t value0;
    uint64_t value8;
    uint64_t value10;
};

struct Object
{
    uint64_t handle;
};

struct VirtualMachine
{
    uint8_t pad0[0x8];
    uint64_t method8;
};

extern void* BSScript_Object_pHandlePolicy;

int BSScript_TypeInfo_GetRawType(const void*);
void* GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj();
VMRefHandle* GameScript_RefrOrInventoryObj_ctor_uint64(VMRefHandle*, uint64_t);
uint64_t BSScript_Object_GetHandle(const Object*);
Object** BSScript_Variable_AsObjectReference(const void*);

uint64_t* BSScript_TypeTraits_GameScript_RefrOrInventoryObj_ExtractFromVariable(uint64_t* result, const void* aVar)
{
    GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj();

    bool isObject = BSScript_TypeInfo_GetRawType(aVar) == 1;
    if ((isObject & isObject))
    {
        Object** reference = BSScript_Variable_AsObjectReference(aVar);
        Object* object = (&*reference)[0];
        if (object != 0)
        {
            VirtualMachine* vm = *reinterpret_cast<VirtualMachine**>(BSScript_Object_pHandlePolicy);
            uint64_t handle = BSScript_Object_GetHandle(object);
            bool valid = reinterpret_cast<bool(__fastcall*)(void*, int, uint64_t)>(
                vm->method8)(BSScript_Object_pHandlePolicy, 0x40, handle);
            if (valid)
            {
                reference = BSScript_Variable_AsObjectReference(aVar);
                object = (&*reference)[0];
                if (object != 0)
                {
                    handle = BSScript_Object_GetHandle(object);
                    VMRefHandle storage;
                    VMRefHandle* ref = GameScript_RefrOrInventoryObj_ctor_uint64(&storage, handle);
                    result[0] = ref->value0;
                    result[1] = ref->value8;
                    result[2] = ref->value10;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_GameScript_RefrOrInventoryObj_ExtractFromVariable

// @f4 0x14143b8f0  bsscript/BSScriptErrorLogger.h:164
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9b68ddba_GetErrorMsg {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_uint64(void*, int, const char*, int, int);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_9b68ddba_GetErrorMsg(Object* apArg1, void* arMessage)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if (apArg1->m10 == BSFixedString_QEmptyString_empty)
        {
            BSsprintf_char_uint64(tmp, 0x400, "Limiting max chain length to %u - %u is too large", 0x80, apArg1->m8->m0->m0);
            BSFixedString_operator_shl(&apArg1->m10, tmp);
        }
    }
    BSFixedString_operator_assign(arMessage, &apArg1->m10);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9b68ddba_GetErrorMsg

// @f4 0x14143b9c0  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_BGSEncounterZone_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_BGSEncounterZone_GetFromStackFrame

// @f4 0x14143ba00  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_BGSImpactDataSet_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSImpactDataSet_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_BGSImpactDataSet_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_BGSImpactDataSet_GetFromStackFrame

// @f4 0x14143ba40  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_BGSMessage_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSMessage_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_BGSMessage_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_BGSMessage_GetFromStackFrame

// @f4 0x14143ba80  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_BGSSoundOutput_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSSoundOutput_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_BGSSoundOutput_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_BGSSoundOutput_GetFromStackFrame

// @f4 0x14143bac0  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_BGSMod_Attachment_Mod_GetFromStackFrame {
struct BSScript_TypeTraits_BGSMod_Attachment_Mod_GetFromStackFrame_Source;
struct BSScript_TypeTraits_BGSMod_Attachment_Mod_GetFromStackFrame_Entry;

struct StackFrame {
    BSScript_TypeTraits_BGSMod_Attachment_Mod_GetFromStackFrame_Source* source;
    uint8_t base[0x30];
    uint32_t count;
};

BSScript_TypeTraits_BGSMod_Attachment_Mod_GetFromStackFrame_Entry* BSScript_Stack_GetStackFrameVariable(BSScript_TypeTraits_BGSMod_Attachment_Mod_GetFromStackFrame_Source* source, StackFrame* container, uint32_t index, uint32_t flags);
void* BSScript_TypeTraits_BGSMod_Attachment_Mod_ExtractFromVariable(BSScript_TypeTraits_BGSMod_Attachment_Mod_GetFromStackFrame_Entry* entry, void* argument);

// Looks up the entry at the index (null when out of range) and forwards it with the argument.
void* BSScript_TypeTraits_BGSMod_Attachment_Mod_GetFromStackFrame(StackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->count) {
        return BSScript_TypeTraits_BGSMod_Attachment_Mod_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->source, akFrame, auiIndex, auiPageHint), arVM);
    }
    return 0;
}
}   // namespace ns_BSScript_TypeTraits_BGSMod_Attachment_Mod_GetFromStackFrame

// @f4 0x14143bb00  bsscript/bsscripttypetraitsobject.inl:340
namespace ns_BSScript_TypeTraits_TESTopic_GetFromStackFrame {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_TESTopic_ExtractFromVariable(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_TESTopic_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_TESTopic_GetFromStackFrame

// @f4 0x14143bb40  bsscript/bsscripttypetraitsobject.inl:424
namespace ns_BSScript_TypeTraits_ActorValueInfo_GetFromStackFrame_BGSTESObjectREFRBindings {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSTESObjectREFRBindings(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSTESObjectREFRBindings(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_ActorValueInfo_GetFromStackFrame_BGSTESObjectREFRBindings

// @f4 0x14143bb80  bsscript/bsscripttypetraitsobject.inl:424
namespace ns_BSScript_TypeTraits_BGSKeyword_GetFromStackFrame_BGSTESObjectREFRBindings {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSTESObjectREFRBindings(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSTESObjectREFRBindings(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_BGSKeyword_GetFromStackFrame_BGSTESObjectREFRBindings

// @f4 0x14143bbc0  bsscript/bsscripttypetraitsobject.inl:424
namespace ns_BSScript_TypeTraits_TESForm_GetFromStackFrame_BGSTESObjectREFRBindings {
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSTESObjectREFRBindings(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSTESObjectREFRBindings(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}
}   // namespace ns_BSScript_TypeTraits_TESForm_GetFromStackFrame_BGSTESObjectREFRBindings

// @f4 0x14143bc00  game/script/BGSGameScriptInventoryObj.h:164
namespace ns_BSScript_TypeTraits_GameScript_FormOrInventoryObj_GetFromStackFrame {
class TESForm;
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
	T* pPtr;
};

namespace BSScript {
	class Object {
	public:
		unsigned __int64 GetHandle() const;
	};

	class TypeInfo {
	public:
		enum RawType { RT_NONE, RT_OBJECT };
		RawType GetRawType() const;
		unsigned __int64 uData;
	};

	class Variable {
	public:
		const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& AsObjectReference() const;
		bool IsObject() const { return VarType.GetRawType() == TypeInfo::RT_OBJECT; }
		TypeInfo VarType;
		unsigned __int64 uiValue;
	};

	class StackFrame;

	class Stack {
	public:
		Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
	};

	class StackFrame {
	public:
		Stack& rkParent;
		StackFrame* pPreviousFrame;
		void* pOwningFunction;
		void* pOwningObjectType;
		unsigned int uiIP;
		Variable kSelf;
		unsigned int uiSize;
		bool bInstructionsValid;
	};

	class IObjectHandlePolicy {
	public:
		virtual ~IObjectHandlePolicy();
		virtual bool HandleIsType(unsigned int auiType, unsigned __int64 aHandle) const;
	};

	class IVirtualMachine;

	template <class T>
	struct TypeTraits;
}

extern BSScript::IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

namespace GameScript {
	class FormOrInventoryObj {
	public:
		FormOrInventoryObj();
		FormOrInventoryObj(unsigned __int64 aHandle);
		TESForm* pFormOrContainer;
		unsigned short usUniqueID;
	};
}

namespace BSScript {
	inline GameScript::FormOrInventoryObj UnpackFormOrInventoryObj(const Variable& var)
	{
		GameScript::FormOrInventoryObj result;
		bool ok = var.IsObject();
		if (ok) {
			Object* obj = var.AsObjectReference().pPtr;
			ok = obj && BSScript_Object_pHandlePolicy->HandleIsType(0, obj->GetHandle());
		}
		if (ok) {
			Object* obj = var.AsObjectReference().pPtr;
			if (obj)
				result = GameScript::FormOrInventoryObj(obj->GetHandle());
		}
		return result;
	}

	template <>
	struct TypeTraits<GameScript::FormOrInventoryObj> {
		static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& aFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM);
	};

	// src: PC_PDB_2019 0x14143bc00
	GameScript::FormOrInventoryObj TypeTraits<GameScript::FormOrInventoryObj>::GetFromStackFrame(const StackFrame& aFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
	{
		return auiIndex < aFrame.uiSize
			? UnpackFormOrInventoryObj(aFrame.rkParent.GetStackFrameVariable(&aFrame, auiIndex, auiPageHint))
			: GameScript::FormOrInventoryObj();
	}
}
}   // namespace ns_BSScript_TypeTraits_GameScript_FormOrInventoryObj_GetFromStackFrame

// @f4 0x14143bce0  game/script/BGSGameScriptInventoryObj.h:232
uint64_t BSScript_Stack_GetStackFrameVariable(uint64_t);
uint64_t BSScript_TypeTraits_GameScript_RefrOrInventoryObj_ExtractFromVariable(uint64_t, uint64_t, uint64_t);
uint64_t GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(uint64_t);

uint64_t *
BSScript_TypeTraits_GameScript_RefrOrInventoryObj_GetFromStackFrame(uint64_t *argument1,uint64_t *argument2,uint32_t argument3,uint64_t argument4,
             uint64_t argument5)

{
  uint64_t stackFrameVariable;
  uint64_t *value2;
  uint8_t value3 [24];
  uint8_t value4 [24];

  if (argument3 < *(uint32_t *)(argument2 + 7)) {
    stackFrameVariable = BSScript_Stack_GetStackFrameVariable((uint64_t)(*argument2));
    value2 = (uint64_t *)BSScript_TypeTraits_GameScript_RefrOrInventoryObj_ExtractFromVariable((uint64_t)(value3),(uint64_t)(stackFrameVariable),(uint64_t)(argument5));
  }
  else {
    value2 = (uint64_t *)GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj((uint64_t)(value4));
  }
  *argument1 = *value2;
  argument1[1] = value2[1];
  argument1[2] = value2[2];
  return argument1;
}

// @f4 0x14143bd40  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_AddItemFunctor {
namespace GameScript {
namespace {
class AddItemFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kAddItemFunctorTypeID = 19;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<AddItemFunctor, kAddItemFunctorTypeID>*)
{
    return kAddItemFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_AddItemFunctor

// @f4 0x14143bd50  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_ApplyHavokImpulseFunctor {
namespace GameScript {
namespace {
class ApplyHavokImpulseFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kApplyHavokImpulseFunctorTypeID = 16;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<ApplyHavokImpulseFunctor, kApplyHavokImpulseFunctorTypeID>*)
{
    return kApplyHavokImpulseFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_ApplyHavokImpulseFunctor

// @f4 0x14143bd60  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_ClearDestructionFunctor {
namespace GameScript {
namespace {
class ClearDestructionFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kClearDestructionFunctorTypeID = 27;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<ClearDestructionFunctor, kClearDestructionFunctorTypeID>*)
{
    return kClearDestructionFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_ClearDestructionFunctor

// @f4 0x14143bd70  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_DamageObjectFunctor {
namespace GameScript {
namespace {
class DamageObjectFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kDamageObjectFunctorTypeID = 2;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<DamageObjectFunctor, kDamageObjectFunctorTypeID>*)
{
    return kDamageObjectFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_DamageObjectFunctor

// @f4 0x14143bd80  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_DeleteFunctor {
namespace GameScript {
namespace {
class DeleteFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kDeleteFunctorTypeID = 5;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<DeleteFunctor, kDeleteFunctorTypeID>*)
{
    return kDeleteFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_DeleteFunctor

// @f4 0x14143bd90  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_DisableFunctor {
namespace GameScript {
namespace {
class DisableFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kDisableFunctorTypeID = 4;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<DisableFunctor, kDisableFunctorTypeID>*)
{
    return kDisableFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_DisableFunctor

// @f4 0x14143bda0  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_DropObjectFunctor {
namespace GameScript {
namespace {
class DropObjectFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kDropObjectFunctorTypeID = 12;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<DropObjectFunctor, kDropObjectFunctorTypeID>*)
{
    return kDropObjectFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_DropObjectFunctor

// @f4 0x14143bdb0  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_DropRefFunctor {
namespace GameScript {
namespace {
class DropRefFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kDropRefFunctorTypeID = 30;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<DropRefFunctor, kDropRefFunctorTypeID>*)
{
    return kDropRefFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_DropRefFunctor

// @f4 0x14143bdc0  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_EnableFunctor {
namespace GameScript {
namespace {
class EnableFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kEnableFunctorTypeID = 3;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<EnableFunctor, kEnableFunctorTypeID>*)
{
    return kEnableFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_EnableFunctor

// @f4 0x14143bdd0  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_ForceAddRemoveRagdollFunctor {
namespace GameScript {
namespace {
class ForceAddRemoveRagdollFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kForceAddRemoveRagdollFunctorTypeID = 15;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<ForceAddRemoveRagdollFunctor, kForceAddRemoveRagdollFunctorTypeID>*)
{
    return kForceAddRemoveRagdollFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_ForceAddRemoveRagdollFunctor

// @f4 0x14143bde0  game/script/BGSGameScriptDelayFunctor.h:140
int GameScript_ConcreteDelayFunctorFactory_GetFunctorType()
{
    return 0;
}

// @f4 0x14143bdf0  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_MoveToNearestNavmeshLocFunctor {
namespace GameScript {
namespace {
class MoveToNearestNavmeshLocFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kMoveToNearestNavmeshLocFunctorTypeID = 26;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<MoveToNearestNavmeshLocFunctor, kMoveToNearestNavmeshLocFunctorTypeID>*)
{
    return kMoveToNearestNavmeshLocFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_MoveToNearestNavmeshLocFunctor

// @f4 0x14143be00  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_MoveToOwnEditorLocFunctor {
namespace GameScript {
namespace {
class MoveToOwnEditorLocFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kMoveToOwnEditorLocFunctorTypeID = 1;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<MoveToOwnEditorLocFunctor, kMoveToOwnEditorLocFunctorTypeID>*)
{
    return kMoveToOwnEditorLocFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_MoveToOwnEditorLocFunctor

// @f4 0x14143be10  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_NonLatentDeleteFunctor {
namespace GameScript {
namespace {
class NonLatentDeleteFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kNonLatentDeleteFunctorTypeID = 9;

// src: RTTI identifies the functor and its type ID in the factory specialization.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<NonLatentDeleteFunctor, kNonLatentDeleteFunctorTypeID>*)
{
    return kNonLatentDeleteFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_NonLatentDeleteFunctor

// @f4 0x14143be20  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_RemoveComponentFunctor {
namespace GameScript {
namespace {
class RemoveComponentFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kRemoveComponentFunctorTypeID = 29;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<RemoveComponentFunctor, kRemoveComponentFunctorTypeID>*)
{
    return kRemoveComponentFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_RemoveComponentFunctor

// @f4 0x14143be30  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_RemoveItemFunctor {
namespace GameScript {
namespace {
class RemoveItemFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kRemoveItemFunctorTypeID = 23;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<RemoveItemFunctor, kRemoveItemFunctorTypeID>*)
{
    return kRemoveItemFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_RemoveItemFunctor

// @f4 0x14143be40  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_ResetFunctor {
namespace GameScript {
namespace {
class ResetFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kResetFunctorTypeID = 17;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<ResetFunctor, kResetFunctorTypeID>*)
{
    return kResetFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_ResetFunctor

// @f4 0x14143be50  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_SetAngleFunctor {
namespace GameScript {
namespace {
class SetAngleFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kSetAngleFunctorTypeID = 7;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<SetAngleFunctor, kSetAngleFunctorTypeID>*)
{
    return kSetAngleFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_SetAngleFunctor

// @f4 0x14143be60  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_SetMotionTypeFunctor {
namespace GameScript {
namespace {
class SetMotionTypeFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kSetMotionTypeFunctorTypeID = 8;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<SetMotionTypeFunctor, kSetMotionTypeFunctorTypeID>*)
{
    return kSetMotionTypeFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_SetMotionTypeFunctor

// @f4 0x14143be70  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_SetPositionFunctor {
namespace GameScript {
namespace {
class SetPositionFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kSetPositionFunctorTypeID = 6;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<SetPositionFunctor, kSetPositionFunctorTypeID>*)
{
    return kSetPositionFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_SetPositionFunctor

// @f4 0x14143be80  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_SetScaleFunctor {
namespace GameScript {
namespace {
class SetScaleFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kSetScaleFunctorTypeID = 11;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<SetScaleFunctor, kSetScaleFunctorTypeID>*)
{
    return kSetScaleFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_SetScaleFunctor

// @f4 0x14143be90  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_WaitFor3DFunctor {
namespace GameScript {
namespace {
class WaitFor3DFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kWaitFor3DFunctorTypeID = 24;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<WaitFor3DFunctor, kWaitFor3DFunctorTypeID>*)
{
    return kWaitFor3DFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_WaitFor3DFunctor

// @f4 0x14143bea0  game/script/BGSGameScriptDelayFunctor.h:140
namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_WaitForResourceRecalcFunctor {
namespace GameScript {
namespace {
class WaitForResourceRecalcFunctor;
}

template <class Functor, uint32_t TypeID>
class ConcreteDelayFunctorFactory;

const uint32_t kWaitForResourceRecalcFunctorTypeID = 28;

// src: RTTI identifies the factory specialization and its type ID.
uint32_t GetFunctorTypeID(const ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, kWaitForResourceRecalcFunctorTypeID>*)
{
    return kWaitForResourceRecalcFunctorTypeID;
}
}
}   // namespace ns_GameScript_ConcreteDelayFunctorFactory_GetFunctorType_WaitForResourceRecalcFunctor

// @f4 0x14143beb0  bscore/BSTArray.inl:865
namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_GetIndex {
typedef uint8_t Entry[8];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count8ByteEntriesFrom8To0(const Entry* const* start, const Entry* const* aWhere) {
    return aWhere[0] - start[1];
}
}   // namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_GetIndex

// @f4 0x14143bec0  bscore/BSTArray.inl:865
int64_t BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}

// @f4 0x14143bed0  game/script/bindings/BGSTESObjectREFRBindings.cpp:574
namespace ns_GameScript_AddItemFunctor_GetType {
namespace GameScript {
namespace {
class AddItemFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const AddItemFunctor*)
{
    return 19;
}
}
}   // namespace ns_GameScript_AddItemFunctor_GetType

// @f4 0x14143bee0  game/script/bindings/BGSTESObjectREFRBindings.cpp:3061
namespace ns_GameScript_ApplyHavokImpulseFunctor_GetType {
namespace GameScript {
namespace {
class ApplyHavokImpulseFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const ApplyHavokImpulseFunctor*)
{
    return 16;
}
}
}   // namespace ns_GameScript_ApplyHavokImpulseFunctor_GetType

// @f4 0x14143bef0  game/script/bindings/BGSTESObjectREFRBindings.cpp:3571
namespace ns_GameScript_ClearDestructionFunctor_GetType {
namespace GameScript {
namespace {
class ClearDestructionFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const ClearDestructionFunctor*)
{
    return 27;
}
}
}   // namespace ns_GameScript_ClearDestructionFunctor_GetType

// @f4 0x14143bf00  game/script/bindings/BGSTESObjectREFRBindings.cpp:2027
namespace ns_GameScript_DamageObjectFunctor_GetType {
namespace GameScript {
namespace {
class DamageObjectFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const DamageObjectFunctor*)
{
    return 2;
}
}
}   // namespace ns_GameScript_DamageObjectFunctor_GetType

// @f4 0x14143bf10  game/script/bindings/BGSTESObjectREFRBindings.cpp:2540
namespace ns_GameScript_DeleteFunctor_GetType {
namespace GameScript {
namespace {
class DeleteFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const DeleteFunctor*)
{
    return 5;
}
}
}   // namespace ns_GameScript_DeleteFunctor_GetType

// @f4 0x14143bf20  game/script/bindings/BGSTESObjectREFRBindings.cpp:2374
namespace ns_GameScript_DisableFunctor_GetType {
struct DisableFunctor;

enum DelayFunctorType
{
    DisableFunctorType = 4
};

DelayFunctorType GameScript_DisableFunctor_GetType(const DisableFunctor* functor)
{
    return DisableFunctorType;
}
}   // namespace ns_GameScript_DisableFunctor_GetType

// @f4 0x14143bf30  game/script/bindings/BGSTESObjectREFRBindings.cpp:2839
namespace ns_GameScript_DropObjectFunctor_GetType {
namespace GameScript {
namespace {
class DropObjectFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const DropObjectFunctor*)
{
    return 12;
}
}
}   // namespace ns_GameScript_DropObjectFunctor_GetType

// @f4 0x14143bf40  game/script/bindings/BGSTESObjectREFRBindings.cpp:1344
namespace ns_GameScript_DropRefFunctor_GetType {
namespace GameScript {
namespace {
class DropRefFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const DropRefFunctor*)
{
    return 30;
}
}
}   // namespace ns_GameScript_DropRefFunctor_GetType

// @f4 0x14143bf50  game/script/bindings/BGSTESObjectREFRBindings.cpp:2199
namespace ns_GameScript_EnableFunctor_GetType {
namespace GameScript {
namespace {
class EnableFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const EnableFunctor*)
{
    return 3;
}
}
}   // namespace ns_GameScript_EnableFunctor_GetType

// @f4 0x14143bf60  game/script/bindings/BGSTESObjectREFRBindings.cpp:2958
namespace ns_GameScript_ForceAddRemoveRagdollFunctor_GetType {
namespace GameScript {
namespace {
class ForceAddRemoveRagdollFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const ForceAddRemoveRagdollFunctor*)
{
    return 15;
}
}
}   // namespace ns_GameScript_ForceAddRemoveRagdollFunctor_GetType

// @f4 0x14143bf70  game/script/bindings/BGSTESObjectREFRBindings.cpp:1716
int GameScript_MoveToFunctor_GetType()
{
    return 0;
}

// @f4 0x14143bf80  game/script/bindings/BGSTESObjectREFRBindings.cpp:1959
namespace ns_GameScript_MoveToNearestNavmeshLocFunctor_GetType {
namespace GameScript {
namespace {
class MoveToNearestNavmeshLocFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const MoveToNearestNavmeshLocFunctor*)
{
    return 26;
}
}
}   // namespace ns_GameScript_MoveToNearestNavmeshLocFunctor_GetType

// @f4 0x14143bf90  game/script/bindings/BGSTESObjectREFRBindings.cpp:1874
namespace ns_GameScript_MoveToOwnEditorLocFunctor_GetType {
namespace GameScript {
namespace {
class MoveToOwnEditorLocFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const MoveToOwnEditorLocFunctor*)
{
    return 1;
}
}
}   // namespace ns_GameScript_MoveToOwnEditorLocFunctor_GetType

// @f4 0x14143bfa0  game/script/bindings/BGSTESObjectREFRBindings.cpp:2615
namespace ns_GameScript_NonLatentDeleteFunctor_GetType {
namespace GameScript {
namespace {
class NonLatentDeleteFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const NonLatentDeleteFunctor*)
{
    return 9;
}
}
}   // namespace ns_GameScript_NonLatentDeleteFunctor_GetType

// @f4 0x14143bfb0  game/script/bindings/BGSTESObjectREFRBindings.cpp:1121
namespace ns_GameScript_RemoveComponentFunctor_GetType {
namespace GameScript {
namespace {
class RemoveComponentFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const RemoveComponentFunctor*)
{
    return 29;
}
}
}   // namespace ns_GameScript_RemoveComponentFunctor_GetType

// @f4 0x14143bfc0  game/script/bindings/BGSTESObjectREFRBindings.cpp:976
namespace ns_GameScript_RemoveItemFunctor_GetType {
namespace GameScript {
namespace {
class RemoveItemFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const RemoveItemFunctor*)
{
    return 23;
}
}
}   // namespace ns_GameScript_RemoveItemFunctor_GetType

// @f4 0x14143bfd0  game/script/bindings/BGSTESObjectREFRBindings.cpp:3179
namespace ns_GameScript_ResetFunctor_GetType {
namespace GameScript {
namespace {
class ResetFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const ResetFunctor*)
{
    return 17;
}
}
}   // namespace ns_GameScript_ResetFunctor_GetType

// @f4 0x14143bfe0  game/script/bindings/BGSTESObjectREFRBindings.cpp:2749
namespace ns_GameScript_SetAngleFunctor_GetType {
namespace GameScript {
namespace {
class SetAngleFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const SetAngleFunctor*)
{
    return 7;
}
}
}   // namespace ns_GameScript_SetAngleFunctor_GetType

// @f4 0x14143bff0  game/script/bindings/BGSTESObjectREFRBindings.cpp:8613
namespace ns_GameScript_SetMotionTypeFunctor_GetType {
namespace GameScript {
namespace {
class SetMotionTypeFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const SetMotionTypeFunctor*)
{
    return 8;
}
}
}   // namespace ns_GameScript_SetMotionTypeFunctor_GetType

// @f4 0x14143c000  game/script/bindings/BGSTESObjectREFRBindings.cpp:2653
namespace ns_GameScript_SetPositionFunctor_GetType {
namespace GameScript {
namespace {
class SetPositionFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const SetPositionFunctor*)
{
    return 6;
}
}
}   // namespace ns_GameScript_SetPositionFunctor_GetType

// @f4 0x14143c010  game/script/bindings/BGSTESObjectREFRBindings.cpp:8409
namespace ns_GameScript_SetScaleFunctor_GetType {
namespace GameScript {
namespace {
class SetScaleFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const SetScaleFunctor*)
{
    return 11;
}
}
}   // namespace ns_GameScript_SetScaleFunctor_GetType

// @f4 0x14143c020  game/script/bindings/BGSTESObjectREFRBindings.cpp:3334
namespace ns_GameScript_WaitFor3DFunctor_GetType {
namespace GameScript {
namespace {
class WaitFor3DFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const WaitFor3DFunctor*)
{
    return 24;
}
}
}   // namespace ns_GameScript_WaitFor3DFunctor_GetType

// @f4 0x14143c030  game/script/bindings/BGSTESObjectREFRBindings.cpp:3443
namespace ns_GameScript_WaitForResourceRecalcFunctor_GetType {
namespace GameScript {
namespace {
class WaitForResourceRecalcFunctor;
}

// src: RTTI identifies the functor and the matching ID in its factory specialization.
uint32_t GetFunctorTypeID(const WaitForResourceRecalcFunctor*)
{
    return 28;
}
}
}   // namespace ns_GameScript_WaitForResourceRecalcFunctor_GetType

// @f4 0x14143c040  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_Actor_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_Actor_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_Actor_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_Actor_HasStub

// @f4 0x14143c050  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_HasStub_TESFaction {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_HasStub_TESFaction();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_HasStub_TESFaction()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_HasStub_TESFaction

// @f4 0x14143c060  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_TESForm_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_TESForm_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_TESForm_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_TESForm_HasStub

// @f4 0x14143c070  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_TESNPC_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_TESNPC_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_TESNPC_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_TESNPC_HasStub

// @f4 0x14143c080  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_HasStub_GameScript_RefrOrInventoryObj {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_GameScript_RefrOrInventoryObj(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_HasStub_GameScript_RefrOrInventoryObj

// @f4 0x14143c090  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_void_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_void_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_void_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_void_HasStub

// @f4 0x14143c0a0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_GameScript_RefrOrInventoryObj_bool_HasStub

// @f4 0x14143c0b0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectREFR_int_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_TESObjectREFR_int_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_TESObjectREFR_int_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_int_HasStub

// @f4 0x14143c0c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectREFR_unsigned_int_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_TESObjectREFR_unsigned_int_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_TESObjectREFR_unsigned_int_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_unsigned_int_HasStub

// @f4 0x14143c0d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectREFR_float_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction0_TESObjectREFR_float_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction0_TESObjectREFR_float_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_float_HasStub

// @f4 0x14143c0e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSEncounterZone_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESObjectREFR_BGSEncounterZone_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSEncounterZone_HasStub

// @f4 0x14143c0f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSLocation_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESObjectREFR_BGSLocation_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSLocation_HasStub

// @f4 0x14143c100  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSScene_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESObjectREFR_BGSScene_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSScene_HasStub

// @f4 0x14143c110  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSVoiceType_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESObjectREFR_BGSVoiceType_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSVoiceType_HasStub

// @f4 0x14143c120  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectREFR_TESKey_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESObjectREFR_TESKey_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_TESKey_HasStub

// @f4 0x14143c130  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectREFR_TESObjectCELL_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESObjectREFR_TESObjectCELL_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_TESObjectCELL_HasStub

// @f4 0x14143c140  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectREFR_TESWorldSpace_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESObjectREFR_TESWorldSpace_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_TESWorldSpace_HasStub

// @f4 0x14143c150  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_HasStub_BGSLocationRefType {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_HasStub_BGSLocationRefType(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_HasStub_BGSLocationRefType

// @f4 0x14143c160  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectREFR_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESObjectREFR_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_void_HasStub

// @f4 0x14143c170  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_TESObjectREFR_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_TESObjectREFR_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_bool_HasStub

// @f4 0x14143c180  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction10_HasStub_uint {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction10_HasStub_uint(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction10_HasStub_uint

// @f4 0x14143c190  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction10_HasStub_BGSTESObjectREFRBindings {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction10_HasStub_BGSTESObjectREFRBindings(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction10_HasStub_BGSTESObjectREFRBindings

// @f4 0x14143c1a0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction11_HasStub_TESObjectREFR {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction11_HasStub_TESObjectREFR(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction11_HasStub_TESObjectREFR

// @f4 0x14143c1b0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_BGSMod {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_BGSMod(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_BGSMod

// @f4 0x14143c1c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_GameScript {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_GameScript(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_GameScript

// @f4 0x14143c1d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_void_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_void_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_void_bool_HasStub

// @f4 0x14143c1e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_GameScript_RefrOrInventoryObj_bool_BGSKeyword {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_GameScript_RefrOrInventoryObj_bool_BGSKeyword(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_GameScript_RefrOrInventoryObj_bool_BGSKeyword

// @f4 0x14143c1f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_BGSListForm {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_BGSListForm(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_BGSListForm

// @f4 0x14143c200  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_bool_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_bool_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_GameScript_RefrOrInventoryObj_bool_bool_HasStub

// @f4 0x14143c210  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_int_BSFixedString_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_int_BSFixedString_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_int_BSFixedString_HasStub

// @f4 0x14143c220  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_unsigned_int_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_unsigned_int_unsigned_int_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_unsigned_int_unsigned_int_HasStub

// @f4 0x14143c230  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_unsigned_int_TESForm_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_unsigned_int_TESForm_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_unsigned_int_TESForm_HasStub

// @f4 0x14143c240  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_float_BSFixedString_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_float_BSFixedString_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_float_BSFixedString_HasStub

// @f4 0x14143c250  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_float_TESObjectREFR_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_float_TESObjectREFR_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_float_TESObjectREFR_HasStub

// @f4 0x14143c260  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_float_ActorValueInfo_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_float_ActorValueInfo_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_float_ActorValueInfo_HasStub

// @f4 0x14143c270  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_TESObjectREFR_BGSKeyword_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_TESObjectREFR_BGSKeyword_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_TESObjectREFR_BGSKeyword_HasStub

// @f4 0x14143c280  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_Actor {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_Actor(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_Actor

// @f4 0x14143c290  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_ArrayWrapper_BGSKeyword {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_ArrayWrapper_BGSKeyword(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_ArrayWrapper_BGSKeyword

// @f4 0x14143c2a0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_unsigned_int_HasStub {
bool BSScript_NativeFunction1_TESObjectREFR_void_unsigned_int_HasStub(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x50) != nullptr;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_unsigned_int_HasStub

// @f4 0x14143c2b0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_void_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_float_HasStub

// @f4 0x14143c2c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_TESObjectREFR_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_void_TESObjectREFR_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_TESObjectREFR_HasStub

// @f4 0x14143c2d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_Actor_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_void_Actor_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_Actor_HasStub

// @f4 0x14143c2e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_BGSLocation_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_void_BGSLocation_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_BGSLocation_HasStub

// @f4 0x14143c2f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_BGSMessage_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_void_BGSMessage_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_BGSMessage_HasStub

// @f4 0x14143c300  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_TESForm_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_void_TESForm_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_TESForm_HasStub

// @f4 0x14143c310  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_void_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_bool_HasStub

// @f4 0x14143c320  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_BSFixedString_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_bool_BSFixedString_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_BSFixedString_HasStub

// @f4 0x14143c330  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_bool_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_float_HasStub

// @f4 0x14143c340  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_TESObjectREFR_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_bool_TESObjectREFR_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_TESObjectREFR_HasStub

// @f4 0x14143c350  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_Actor_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_bool_Actor_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_Actor_HasStub

// @f4 0x14143c360  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_BGSKeyword_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_bool_BGSKeyword_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_BGSKeyword_HasStub

// @f4 0x14143c370  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_BGSLocationRefType_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_bool_BGSLocationRefType_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_BGSLocationRefType_HasStub

// @f4 0x14143c380  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_TESObjectREFR_bool_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_bool_HasStub

// @f4 0x14143c390  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_GameScript_RefrOrInventoryObj {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_GameScript_RefrOrInventoryObj(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_GameScript_RefrOrInventoryObj

// @f4 0x14143c3a0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_GameScript_RefrOrInventoryObj_Actor_float {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_GameScript_RefrOrInventoryObj_Actor_float(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_GameScript_RefrOrInventoryObj_Actor_float

// @f4 0x14143c3b0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_GameScript_RefrOrInventoryObj_Actor_bool {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_GameScript_RefrOrInventoryObj_Actor_bool(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_GameScript_RefrOrInventoryObj_Actor_bool

// @f4 0x14143c3c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_TESFaction {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_TESFaction(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_TESFaction

// @f4 0x14143c3d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_TESNPC {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_TESNPC(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_TESNPC

// @f4 0x14143c3e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_GameScript_BGSMod_Attachment_Mod {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction2_HasStub_GameScript_BGSMod_Attachment_Mod();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction2_HasStub_GameScript_BGSMod_Attachment_Mod()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_GameScript_BGSMod_Attachment_Mod

// @f4 0x14143c3f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESObjectREFR_int_BGSKeyword_BGSKeyword_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_TESObjectREFR_int_BGSKeyword_BGSKeyword_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_int_BGSKeyword_BGSKeyword_HasStub

// @f4 0x14143c400  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_TESObjectREFR_uint_BGSKeyword_BGSTESObjectREFRBindings {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_TESObjectREFR_uint_BGSKeyword_BGSTESObjectREFRBindings(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_TESObjectREFR_uint_BGSKeyword_BGSTESObjectREFRBindings

// @f4 0x14143c410  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_TESObjectREFR_uint_BGSKeyword_BGSTESObjectREFRBindings_2 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_TESObjectREFR_uint_BGSKeyword_BGSTESObjectREFRBindings_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_TESObjectREFR_uint_BGSKeyword_BGSTESObjectREFRBindings_2

// @f4 0x14143c420  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_ArrayWrapper_float {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_ArrayWrapper_float(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_ArrayWrapper_float

// @f4 0x14143c430  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_Actor_BGSKeyword {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_Actor_BGSKeyword(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_Actor_BGSKeyword

// @f4 0x14143c440  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_ArrayWrapper_BGSKeyword_uint {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction2_HasStub_ArrayWrapper_BGSKeyword_uint();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction2_HasStub_ArrayWrapper_BGSKeyword_uint()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_ArrayWrapper_BGSKeyword_uint

// @f4 0x14143c450  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_TESObjectREFR_ArrayWrapper_BGSKeyword {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_TESObjectREFR_ArrayWrapper_BGSKeyword(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_TESObjectREFR_ArrayWrapper_BGSKeyword

// @f4 0x14143c460  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_TESForm_float {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_TESForm_float(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_TESForm_float

// @f4 0x14143c470  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_ArrayWrapper_ActorValueInfo {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_ArrayWrapper_ActorValueInfo(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_ArrayWrapper_ActorValueInfo

// @f4 0x14143c480  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_TESObjectREFR_BSFixedString {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_TESObjectREFR_BSFixedString(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_TESObjectREFR_BSFixedString

// @f4 0x14143c490  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_int_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_int_HasStub

// @f4 0x14143c4a0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_float_HasStub

// @f4 0x14143c4b0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_BSFixedString_bool_HasStub

// @f4 0x14143c4c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_float_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_TESObjectREFR_void_float_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_float_float_HasStub

// @f4 0x14143c4d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_TESObjectREFR_BGSKeyword {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_TESObjectREFR_BGSKeyword(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_TESObjectREFR_BGSKeyword

// @f4 0x14143c4e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_TESObjectREFR_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_TESObjectREFR_void_TESObjectREFR_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_TESObjectREFR_bool_HasStub

// @f4 0x14143c4f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_Actor_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_TESObjectREFR_void_Actor_unsigned_int_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_Actor_unsigned_int_HasStub

// @f4 0x14143c500  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_BGSKeyword_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_TESObjectREFR_void_BGSKeyword_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_BGSKeyword_bool_HasStub

// @f4 0x14143c510  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_BGSLocation {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_BGSLocation(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_BGSLocation

// @f4 0x14143c520  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_TESObjectREFR_TESForm {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_TESObjectREFR_TESForm(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_TESObjectREFR_TESForm

// @f4 0x14143c530  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_ActorValueInfo_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_TESObjectREFR_void_ActorValueInfo_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_ActorValueInfo_float_HasStub

// @f4 0x14143c540  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_TESForm_unsigned_int_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction2_TESObjectREFR_void_TESForm_unsigned_int_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction2_TESObjectREFR_void_TESForm_unsigned_int_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_TESForm_unsigned_int_HasStub

// @f4 0x14143c550  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_bool_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_TESObjectREFR_void_bool_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_void_bool_bool_HasStub

// @f4 0x14143c560  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_bool_BSFixedString {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_bool_BSFixedString(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_bool_BSFixedString

// @f4 0x14143c570  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESObjectREFR_bool_unsigned_int_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_TESObjectREFR_bool_unsigned_int_bool_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_bool_unsigned_int_bool_HasStub

// @f4 0x14143c580  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESObjectREFR_bool_TESObjectREFR_bool_HasStub {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction2_TESObjectREFR_bool_TESObjectREFR_bool_HasStub();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction2_TESObjectREFR_bool_TESObjectREFR_bool_HasStub()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_bool_TESObjectREFR_bool_HasStub

// @f4 0x14143c590  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_TESObjectREFR_bool_TESForm_unsigned_int_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_TESObjectREFR_bool_TESForm_unsigned_int_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_TESObjectREFR_bool_TESForm_unsigned_int_HasStub

// @f4 0x14143c5a0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_TESObjectREFR_bool {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction2_HasStub_TESObjectREFR_bool();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction2_HasStub_TESObjectREFR_bool()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_TESObjectREFR_bool

// @f4 0x14143c5b0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_HasStub_TESNPC {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_TESNPC(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_TESNPC

// @f4 0x14143c5c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_HasStub_GameScript_RefrOrInventoryObj_float {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_GameScript_RefrOrInventoryObj_float(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_GameScript_RefrOrInventoryObj_float

// @f4 0x14143c5d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_HasStub_GameScript_RefrOrInventoryObj_BSFixedString {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction3_HasStub_GameScript_RefrOrInventoryObj_BSFixedString();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction3_HasStub_GameScript_RefrOrInventoryObj_BSFixedString()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_GameScript_RefrOrInventoryObj_BSFixedString

// @f4 0x14143c5e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_TESObjectREFR_void_float_float_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_TESObjectREFR_void_float_float_float_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_TESObjectREFR_void_float_float_float_HasStub

// @f4 0x14143c5f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_HasStub_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings

// @f4 0x14143c600  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_HasStub_BSFixedString_float {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_BSFixedString_float(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_BSFixedString_float

// @f4 0x14143c610  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_HasStub_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings_2 {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction3_HasStub_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings_2();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction3_HasStub_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings_2()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings_2

// @f4 0x14143c620  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_HasStub_BGSComponent {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_BGSComponent(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_BGSComponent

// @f4 0x14143c630  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_HasStub_BGSKeyword {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_BGSKeyword(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_BGSKeyword

// @f4 0x14143c640  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction3_HasStub_FormOrInventoryObj {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction3_HasStub_FormOrInventoryObj(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction3_HasStub_FormOrInventoryObj

// @f4 0x14143c650  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction4_HasStub_TESObjectREFR_float_bool {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction4_HasStub_TESObjectREFR_float_bool(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction4_HasStub_TESObjectREFR_float_bool

// @f4 0x14143c660  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction4_HasStub_BGSKeyword {
class BSFile;
class TESFile {
public:
    bool IsValid();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::IsValid()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction4_HasStub_BGSKeyword

// @f4 0x14143c670  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction4_HasStub_TESTopic {
class BSFile;
class TESFile {
public:
    bool BSScript_NativeFunction4_HasStub_TESTopic();

    void* vtable;

    uint8_t pad8[0x48];
    BSFile* handle;
};

bool TESFile::BSScript_NativeFunction4_HasStub_TESTopic()
{
    return handle != 0;
}
}   // namespace ns_BSScript_NativeFunction4_HasStub_TESTopic

// @f4 0x14143c680  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction4_HasStub_TESObjectREFR_bool_float {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction4_HasStub_TESObjectREFR_bool_float(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction4_HasStub_TESObjectREFR_bool_float

// @f4 0x14143c690  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction4_HasStub_uint {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction4_HasStub_uint(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction4_HasStub_uint

// @f4 0x14143c6a0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction4_HasStub_GameScript {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction4_HasStub_GameScript(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction4_HasStub_GameScript

// @f4 0x14143c6b0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction5_HasStub_GameScript_RefrOrInventoryObj_TESForm {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction5_HasStub_GameScript_RefrOrInventoryObj_TESForm(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction5_HasStub_GameScript_RefrOrInventoryObj_TESForm

// @f4 0x14143c6c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction5_HasStub_GameScript_RefrOrInventoryObj_bool {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction5_HasStub_GameScript_RefrOrInventoryObj_bool(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction5_HasStub_GameScript_RefrOrInventoryObj_bool

// @f4 0x14143c6d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction5_HasStub_BGSSoundOutput {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction5_HasStub_BGSSoundOutput(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction5_HasStub_BGSSoundOutput

// @f4 0x14143c6e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction5_HasStub_BSFixedString_float {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction5_HasStub_BSFixedString_float(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction5_HasStub_BSFixedString_float

// @f4 0x14143c6f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction5_HasStub_bool_BSFixedString {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction5_HasStub_bool_BSFixedString(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction5_HasStub_bool_BSFixedString

// @f4 0x14143c700  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction6_HasStub_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction6_HasStub_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction6_HasStub_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings

// @f4 0x14143c710  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction6_HasStub_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings_2 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction6_HasStub_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings_2(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction6_HasStub_TESObjectREFR_BSFixedString_float_BGSTESObjectREFRBindings_2

// @f4 0x14143c720  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction7_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction7_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction7_HasStub

// @f4 0x14143c730  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction8_HasStub_BGSTESObjectREFRBindings {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction8_HasStub_BGSTESObjectREFRBindings(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction8_HasStub_BGSTESObjectREFRBindings

// @f4 0x14143c740  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction8_HasStub_bool {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction8_HasStub_bool(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction8_HasStub_bool

// @f4 0x14143c750  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction9_HasStub_TESObjectREFR {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction9_HasStub_TESObjectREFR(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction9_HasStub_TESObjectREFR

// @f4 0x14143c760  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_AnimCallbackMgr {
namespace GameScript
{
class AnimCallbackMgr;
namespace Internal { class AnimationCallbacks; }
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
struct BSTScatterTableDefaultKVStorage {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Key, class Value, class Storage, class Hash> struct BSTScatterTableTraits {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

typedef BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> AnimationCallbacksPtr;
typedef BSTScatterTableEntry<unsigned, AnimationCallbacksPtr, BSTScatterTableDefaultKVStorage> AnimCallbackEntry;
extern const AnimCallbackEntry BSTScatterTableKernel_deadbeef_AnimationCallbacks;

class AnimCallbackMapKernel
    : BSTScatterTableTraits<unsigned, AnimationCallbacksPtr, BSTScatterTableDefaultKVStorage,
                            BSTScatterTableDefaultHashPolicy<unsigned>>,
      BSTScatterTableDefaultHashPolicy<unsigned>
{
protected:
    AnimCallbackMapKernel() : capacity(0), freeCount(0), endEntry(&BSTScatterTableKernel_deadbeef_AnimationCallbacks) { lastFree = 0; }

private:
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    const AnimCallbackEntry* endEntry;
};

class AnimCallbackTable : AnimCallbackMapKernel
{
public:
    AnimCallbackTable() : entries(nullptr) {}

private:
    BSTScatterTableHeapAllocator<AnimCallbackEntry> allocator;
    AnimCallbackEntry* entries;
};

struct AnimCallbackMap : BSTScatterTableDefaultKVStorage, AnimCallbackTable {};

extern GameScript::AnimCallbackMgr* BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Policy> struct BSTSDMTraits { typedef T Object; typedef Policy Storage; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Storage {};

template <class T, template <class> class Storage>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T>>>
{
public:
    static void InitSDM();

protected:
    explicit BSTSingletonSDM(T* instance) { BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr = instance; }
};

struct AnimCallbackLock : BSSpinLock
{
    AnimCallbackLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

class GameScript::AnimCallbackMgr : public BSTSingletonSDM<AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer>
{
public:
    AnimCallbackMgr() : BSTSingletonSDM(this), lock(AnimCallbackLock()), callbacks() {}

private:
    AnimCallbackLock lock;
    AnimCallbackMap callbacks;
};

extern __declspec(align(8)) unsigned char BSTSingletonSDMOpStaticBuffer_GameScript_AnimCallbackMgr_QBuffer_cBuffer[sizeof(GameScript::AnimCallbackMgr)];

// src: PDB 1.10.155
template <>
void BSTSingletonSDM<GameScript::AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer>::InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr) {
        BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr = new (BSTSingletonSDMOpStaticBuffer_GameScript_AnimCallbackMgr_QBuffer_cBuffer) GameScript::AnimCallbackMgr;
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_AnimCallbackMgr

// @f4 0x14143c7c0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_AnimCallbackMgr {
namespace GameScript
{
class AnimCallbackMgr;
namespace Internal { class AnimationCallbacks; }
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
struct BSTScatterTableDefaultKVStorage {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Key, class Value, class Storage, class Hash> struct BSTScatterTableTraits {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

typedef BSTSmartPointer<GameScript::Internal::AnimationCallbacks, BSTSmartPointerIntrusiveRefCount> AnimationCallbacksPtr;
typedef BSTScatterTableEntry<unsigned, AnimationCallbacksPtr, BSTScatterTableDefaultKVStorage> AnimCallbackEntry;
extern const AnimCallbackEntry BSTScatterTableKernel_deadbeef_AnimationCallbacks;

class AnimCallbackMapKernel
    : BSTScatterTableTraits<unsigned, AnimationCallbacksPtr, BSTScatterTableDefaultKVStorage,
                            BSTScatterTableDefaultHashPolicy<unsigned>>,
      BSTScatterTableDefaultHashPolicy<unsigned>
{
protected:
    AnimCallbackMapKernel() : capacity(0), freeCount(0), endEntry(&BSTScatterTableKernel_deadbeef_AnimationCallbacks) { lastFree = 0; }

private:
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    const AnimCallbackEntry* endEntry;
};

class AnimCallbackTable : AnimCallbackMapKernel
{
public:
    AnimCallbackTable() : entries(nullptr) {}

private:
    BSTScatterTableHeapAllocator<AnimCallbackEntry> allocator;
    AnimCallbackEntry* entries;
};

struct AnimCallbackMap : BSTScatterTableDefaultKVStorage, AnimCallbackTable {};

extern GameScript::AnimCallbackMgr* BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Policy> struct BSTSDMTraits { typedef T Object; typedef Policy Storage; };
template <class Traits>
struct BSTSingletonSDMBase : Traits, Traits::Storage
{
    static void InitSDM();
};

template <class T, template <class> class Storage>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T>>>
{
protected:
    explicit BSTSingletonSDM(T* instance) { BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr = instance; }
};

struct AnimCallbackLock : BSSpinLock
{
    AnimCallbackLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

class GameScript::AnimCallbackMgr : public BSTSingletonSDM<AnimCallbackMgr, BSTSingletonSDMOpStaticBuffer>
{
public:
    AnimCallbackMgr() : BSTSingletonSDM(this), lock(AnimCallbackLock()), callbacks() {}

private:
    AnimCallbackLock lock;
    AnimCallbackMap callbacks;
};

extern __declspec(align(8)) unsigned char BSTSingletonSDMOpStaticBuffer_GameScript_AnimCallbackMgr_QBuffer_cBuffer[sizeof(GameScript::AnimCallbackMgr)];

// src: PDB 1.10.155
template <>
void BSTSingletonSDMBase<BSTSDMTraits<GameScript::AnimCallbackMgr,
                                      BSTSingletonSDMOpStaticBuffer<GameScript::AnimCallbackMgr>>>::InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr) {
        BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr = new (BSTSingletonSDMOpStaticBuffer_GameScript_AnimCallbackMgr_QBuffer_cBuffer) GameScript::AnimCallbackMgr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_AnimCallbackMgr

// @f4 0x14143c820  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BGSLocationRefType_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_BGSLocationRefType_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_BGSLocationRefType_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSScrapArrayAllocator_InitialReserve

// @f4 0x14143c860  game/script/bindings/BGSTESObjectREFRBindings.cpp:567
// Always true (a trivial override).
bool GameScript_AddItemFunctor_IsLatent()
{
    return true;
}

// @f4 0x14143c870  game/script/bindings/BGSTESObjectREFRBindings.cpp:3054
namespace ns_GameScript_ApplyHavokImpulseFunctor_IsLatent {
// Always true (a trivial override).
bool GameScript_ApplyHavokImpulseFunctor_IsLatent()
{
    return true;
}
}   // namespace ns_GameScript_ApplyHavokImpulseFunctor_IsLatent

// @f4 0x14143c880  game/script/bindings/BGSTESObjectREFRBindings.cpp:3564
// Always true (a trivial override).
bool GameScript_ClearDestructionFunctor_IsLatent()
{
    return true;
}

// @f4 0x14143c890  game/script/bindings/BGSTESObjectREFRBindings.cpp:2020
// Always true (a trivial override).
bool GameScript_DamageObjectFunctor_IsLatent()
{
    return true;
}

// @f4 0x14143c8a0  game/script/bindings/BGSTESObjectREFRBindings.cpp:2533
namespace ns_GameScript_DeleteFunctor_IsLatent {
// Always true (a trivial override).
bool GameScript_DeleteFunctor_IsLatent()
{
    return true;
}
}   // namespace ns_GameScript_DeleteFunctor_IsLatent

// @f4 0x14143c8b0  game/script/bindings/BGSTESObjectREFRBindings.cpp:2363
namespace ns_GameScript_DisableFunctor_IsLatent {
struct DisableFunctor
{
    uint32_t GameScript_DisableFunctor_IsLatent() const;

    uint8_t unk00[0x1C];
    uint8_t unkBits : 1; // 0x1C
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t DisableFunctor::GameScript_DisableFunctor_IsLatent() const
{
    return flag;
}
}   // namespace ns_GameScript_DisableFunctor_IsLatent

// @f4 0x14143c8c0  game/script/bindings/BGSTESObjectREFRBindings.cpp:2832
// Always true (a trivial override).
bool GameScript_DropObjectFunctor_IsLatent()
{
    return true;
}

// @f4 0x14143c8d0  game/script/bindings/BGSTESObjectREFRBindings.cpp:1337
// Always true (a trivial override).
bool GameScript_DropRefFunctor_IsLatent()
{
    return true;
}

// @f4 0x14143c8e0  game/script/bindings/BGSTESObjectREFRBindings.cpp:2188
namespace ns_GameScript_EnableFunctor_IsLatent {
struct EnableFunctor
{
    uint32_t GameScript_EnableFunctor_IsLatent() const;

    uint8_t unk00[0x24];
    uint8_t unkBits : 1; // 0x24
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t EnableFunctor::GameScript_EnableFunctor_IsLatent() const
{
    return flag;
}
}   // namespace ns_GameScript_EnableFunctor_IsLatent

// @f4 0x14143c8f0  game/script/bindings/BGSTESObjectREFRBindings.cpp:2951
// Always true (a trivial override).
bool GameScript_ForceAddRemoveRagdollFunctor_IsLatent()
{
    return true;
}

// @f4 0x14143c900  game/script/bindings/BGSTESObjectREFRBindings.cpp:1552
namespace ns_GameScript_MoveToBaseFunctor_IsLatent {
// Always true (a trivial override).
bool GameScript_MoveToBaseFunctor_IsLatent()
{
    return true;
}
}   // namespace ns_GameScript_MoveToBaseFunctor_IsLatent

// @f4 0x14143c910  game/script/bindings/BGSTESObjectREFRBindings.cpp:2608
// Always false (a trivial override).
bool GameScript_NonLatentDeleteFunctor_IsLatent()
{
    return false;
}

// @f4 0x14143c920  game/script/bindings/BGSTESObjectREFRBindings.cpp:1114
namespace ns_GameScript_RemoveComponentFunctor_IsLatent {
// Always true (a trivial override).
bool GameScript_RemoveComponentFunctor_IsLatent()
{
    return true;
}
}   // namespace ns_GameScript_RemoveComponentFunctor_IsLatent

// @f4 0x14143c930  game/script/bindings/BGSTESObjectREFRBindings.cpp:969
// Always true (a trivial override).
bool GameScript_RemoveItemFunctor_IsLatent()
{
    return true;
}

// @f4 0x14143c940  game/script/bindings/BGSTESObjectREFRBindings.cpp:3172
// Always true (a trivial override).
bool GameScript_ResetFunctor_IsLatent()
{
    return true;
}

// @f4 0x14143c950  game/script/bindings/BGSTESObjectREFRBindings.cpp:8606
namespace ns_GameScript_SetMotionTypeFunctor_IsLatent {
// Always true (a trivial override).
bool GameScript_SetMotionTypeFunctor_IsLatent()
{
    return true;
}
}   // namespace ns_GameScript_SetMotionTypeFunctor_IsLatent

// @f4 0x14143c960  game/script/bindings/BGSTESObjectREFRBindings.cpp:8402
// Always true (a trivial override).
bool GameScript_SetScaleFunctor_IsLatent()
{
    return true;
}

// @f4 0x14143c970  game/script/bindings/BGSTESObjectREFRBindings.cpp:3323
// Always true (a trivial override).
bool GameScript_WaitFor3DFunctor_IsLatent()
{
    return true;
}

// @f4 0x14143c980  game/script/bindings/BGSTESObjectREFRBindings.cpp:3432
// Always true (a trivial override).
bool GameScript_WaitForResourceRecalcFunctor_IsLatent()
{
    return true;
}

// @f4 0x14143c990  game/script/BGSGameScriptInventoryObj.h:116
namespace ns_BSScript_SelfTraits_GameScript_RefrOrInventoryObj_IsValid {
// src: reasoned layout: the object starts with a pointer that, when set, makes the test true at once.
struct RefrOrInventoryObj {
    void* value;  // 00
};

bool GameScript_IsInContainer_RefrOrInventoryObj(RefrOrInventoryObj* holder);

// src: reasoned; name unknown. True when the held pointer is set, otherwise asks GameScript_IsInContainer_RefrOrInventoryObj.
bool BSScript_SelfTraits_GameScript_RefrOrInventoryObj_IsValid(RefrOrInventoryObj* arSelf)
{
    return arSelf->value != 0 || GameScript_IsInContainer_RefrOrInventoryObj(arSelf);
}
}   // namespace ns_BSScript_SelfTraits_GameScript_RefrOrInventoryObj_IsValid

// @f4 0x14143c9c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_AnimCallbackMgr {
extern "C" void* BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;
extern "C" void BSTScatterTableKernel_NoOpFunctor_AnimationCallbacks(void);
extern "C" void BSTScatterTableBase_KillTable_AnimationCallbacks(void* self, void (*fn)(void), uint8_t flag);

extern "C" void BSTSingletonSDM_KillSDM_AnimCallbackMgr(void)
{
    void* p = BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;
    if (p != nullptr) {
        BSTScatterTableBase_KillTable_AnimationCallbacks(reinterpret_cast<uint8_t*>(p) + 0x18, BSTScatterTableKernel_NoOpFunctor_AnimationCallbacks, 1);
        BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_AnimCallbackMgr

// @f4 0x14143ca00  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_AnimCallbackMgr {
struct Manager
{
    char pad00[0x18];
    char registry[1];           // 0x18
};

extern Manager* BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr;

void BSTScatterTableKernel_NoOpFunctor_AnimationCallbacks();
void BSTScatterTableBase_KillTable_AnimationCallbacks(void* registry, void (*callback)(), bool flag);

void BSTSingletonSDMBase_KillSDM_GameScript()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr)
    {
        BSTScatterTableBase_KillTable_AnimationCallbacks(BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr->registry, BSTScatterTableKernel_NoOpFunctor_AnimationCallbacks, true);
        BSTSingletonSDMBase_pinstanceS_AnimCallbackMgr = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_AnimCallbackMgr

// @f4 0x14143ca40  game/script/bindings/BGSTESObjectREFRBindings.cpp:1975
namespace ns_GameScript_MoveToNearestNavmeshLocFunctor_LoadImpl {
void GameScript_MoveToBaseFunctor_LoadBaseData();

void GameScript_MoveToNearestNavmeshLocFunctor_LoadImpl(void)
{
    GameScript_MoveToBaseFunctor_LoadBaseData();
    return;
}
}   // namespace ns_GameScript_MoveToNearestNavmeshLocFunctor_LoadImpl

// @f4 0x14143ca50  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_GameScript_Actor {
class Actor;
namespace GameScript {
class RefrOrInventoryObj;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_GameScript_RefrOrInventoryObj_Actor(BSScript::Variable& baseValue, BSScript::NativeFunction0<GameScript::RefrOrInventoryObj, Actor*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_GameScript_RefrOrInventoryObj_Actor(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<GameScript::RefrOrInventoryObj, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_GameScript_Actor

// @f4 0x14143cab0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_TESFaction {
namespace GameScript {
class RefrOrInventoryObj;
}
class TESFaction;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_GameScript_TESFaction(BSScript::Variable& baseValue, BSScript::NativeFunction0<GameScript::RefrOrInventoryObj, TESFaction*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_GameScript_TESFaction(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<GameScript::RefrOrInventoryObj, TESFaction*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_TESFaction

// @f4 0x14143cb10  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_TESForm {
namespace GameScript {
class RefrOrInventoryObj;
}
class TESForm;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_GameScript_TESForm(BSScript::Variable& baseValue, BSScript::NativeFunction0<GameScript::RefrOrInventoryObj, TESForm*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_GameScript_TESForm(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<GameScript::RefrOrInventoryObj, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_TESForm

// @f4 0x14143cb70  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_TESNPC {
namespace GameScript {
class RefrOrInventoryObj;
}
class TESNPC;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_GameScript_RefrOrInventoryObj_TESNPC(BSScript::Variable& baseValue, BSScript::NativeFunction0<GameScript::RefrOrInventoryObj, TESNPC*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_GameScript_RefrOrInventoryObj_TESNPC(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<GameScript::RefrOrInventoryObj, TESNPC*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_TESNPC

// @f4 0x14143cbd0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_GameScript_TESObjectREFR {
namespace GameScript {
class RefrOrInventoryObj;
}
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_GameScript_RefrOrInventoryObj_TESObjectREFR(BSScript::Variable& baseValue, BSScript::NativeFunction0<GameScript::RefrOrInventoryObj, TESObjectREFR*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_GameScript_RefrOrInventoryObj_TESObjectREFR(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<GameScript::RefrOrInventoryObj, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_GameScript_TESObjectREFR

// @f4 0x14143cc30  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_GameScript_RefrOrInventoryObj {
namespace GameScript {
class RefrOrInventoryObj;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_GameScript_RefrOrInventoryObj_0(BSScript::Variable& baseValue, BSScript::NativeFunction0<GameScript::RefrOrInventoryObj, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_GameScript_RefrOrInventoryObj_0(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<GameScript::RefrOrInventoryObj, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_GameScript_RefrOrInventoryObj

// @f4 0x14143cc90  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_GameScript_bool {
namespace GameScript {
class RefrOrInventoryObj;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_GameScript_RefrOrInventoryObj_bool(BSScript::Variable& baseValue, BSScript::NativeFunction0<GameScript::RefrOrInventoryObj, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_GameScript_RefrOrInventoryObj_bool(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<GameScript::RefrOrInventoryObj, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_GameScript_bool

// @f4 0x14143ccf0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectREFR_int_MarshallAndDispatch {
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_int(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_int(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectREFR, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_int_MarshallAndDispatch

// @f4 0x14143cd50  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectREFR_unsigned_int_MarshallAndDispatch {
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, unsigned int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectREFR, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_unsigned_int_MarshallAndDispatch

// @f4 0x14143cdb0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectREFR_float_MarshallAndDispatch {
struct ScriptFrame;
struct ScriptResult;
struct ScriptVM;
struct ScriptTarget;

struct StackFrame
{
    ScriptFrame* frame;
};

typedef float (*ScriptCallback)(ScriptVM* vm, uint32_t stackId, ScriptTarget* target);

struct NativeScriptCall
{
    uint8_t functionMetadata[0x50];
    ScriptCallback callback;
};

uint32_t BSScript_Stack_GetPageForFrame(ScriptFrame* frame, StackFrame* stack);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_float(ScriptResult* output, ScriptCallback callback, ScriptVM* vm,
                   uint32_t stackId, ScriptResult* result);

bool BSScript_NativeFunction0_TESObjectREFR_float_MarshallAndDispatch(NativeScriptCall* call, ScriptResult* arSelf, ScriptVM* arVM,
                   uint32_t auiStackID, ScriptResult* arRetVal, StackFrame* arStackFrame)
{
    BSScript_Stack_GetPageForFrame(arStackFrame->frame, arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_float(arSelf, call->callback, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_float_MarshallAndDispatch

// @f4 0x14143ce10  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_BGSEncounterZone {
class BGSEncounterZone;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_BGSEncounterZone(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, BGSEncounterZone*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_BGSEncounterZone(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectREFR, BGSEncounterZone*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_BGSEncounterZone

// @f4 0x14143ce70  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSLocation_MarshallAndDispatch {
class BGSLocation;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_BGSLocation(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, BGSLocation*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_BGSLocation(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectREFR, BGSLocation*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSLocation_MarshallAndDispatch

// @f4 0x14143ced0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSScene_MarshallAndDispatch {
__int64 BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_BGSScene(__int64 arSelf, __int64 pStub, __int64 arVM, int auiStackID, __int64 arRetVal);  // StubHandler::CallStub
void BSScript_Stack_GetPageForFrame(__int64 aParent, __int64 arStackFrame);  // BSScript::Stack::GetPageForFrame

// BSScript::StackFrame: the parent page pointer is the first field.
struct StackFrame
{
    __int64 rkParent;
};

// BSScript::NativeFunction0<...>: the stub pointer sits at offset 0x50.
struct NativeFunction
{
    char gap[0x50];
    __int64 pStub;
};

// BSScript::NativeFunction0<TESObjectREFR,BGSScene *>::MarshallAndDispatch  // src: PDB 1.10.155
__int64 BSScript_NativeFunction0_TESObjectREFR_BGSScene_MarshallAndDispatch(NativeFunction* pThis, __int64 arSelf, __int64 arVM, int auiStackID, __int64 arRetVal, StackFrame* arStackFrame)
{
    BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, (__int64)arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_BGSScene(arSelf, pThis->pStub, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSScene_MarshallAndDispatch

// @f4 0x14143cf30  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSVoiceType_MarshallAndDispatch {
class BGSVoiceType;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSVoiceType(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, BGSVoiceType*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSVoiceType(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectREFR, BGSVoiceType*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_BGSVoiceType_MarshallAndDispatch

// @f4 0x14143cf90  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectREFR_TESKey_MarshallAndDispatch {
class TESKey;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESKey(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, TESKey*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESKey(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectREFR, TESKey*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_TESKey_MarshallAndDispatch

// @f4 0x14143cff0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectREFR_TESObjectCELL_MarshallAndDispatch {
class TESObjectCELL;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_TESObjectCELL(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, TESObjectCELL*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_TESObjectCELL(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectREFR, TESObjectCELL*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_TESObjectCELL_MarshallAndDispatch

// @f4 0x14143d050  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectREFR_TESWorldSpace_MarshallAndDispatch {
struct ScriptStack;
struct ScriptValue;
struct ScriptVM;
struct TESObjectREFR;
struct TESWorldSpace;

struct StackFrame
{
    ScriptStack* stack;
};

typedef TESWorldSpace* (*NativeCallback)(ScriptVM* vm, uint32_t stackId, TESObjectREFR* object);

struct NativeScriptCall
{
    uint8_t functionMetadata[0x50];
    NativeCallback callback;
};

uint32_t BSScript_Stack_GetPageForFrame(ScriptStack* stack, StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESWorldSpace(ScriptValue* self, NativeCallback callback, ScriptVM* vm,
                   uint32_t stackId, ScriptValue* result);

bool BSScript_NativeFunction0_TESObjectREFR_TESWorldSpace_MarshallAndDispatch(NativeScriptCall* call, ScriptValue* arSelf, ScriptVM* arVM,
                   uint32_t auiStackID, ScriptValue* arRetVal, StackFrame* arStackFrame)
{
    BSScript_Stack_GetPageForFrame(arStackFrame->stack, arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESWorldSpace(arSelf, call->callback, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_TESWorldSpace_MarshallAndDispatch

// @f4 0x14143d0b0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_BGSLocationRefType {
class BGSLocationRefType;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

template <class T>
class ArrayWrapper {};

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSLocationRefType(BSScript::Variable& baseValue, void* callback, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R>
class NativeFunction0 {
public:
    virtual ~NativeFunction0() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction0<TESObjectREFR, BSScript::ArrayWrapper<BGSLocationRefType*>>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSLocationRefType(arSelf, callback, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction0_MarshallAndDispatch_BGSLocationRefType

// @f4 0x14143d110  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectREFR_void_MarshallAndDispatch {
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings_2(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectREFR, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_void_MarshallAndDispatch

// @f4 0x14143d170  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_TESObjectREFR_bool_MarshallAndDispatch {
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_bool(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_TESObjectREFR_bool(arSelf, callback, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<TESObjectREFR, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_TESObjectREFR_bool_MarshallAndDispatch

// @f4 0x14143d1d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction10_MarshallAndDispatch_BGSTESObjectREFRBindings {
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSMessage;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSLocation* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSMessage* BSScript_TypeTraits_BGSMessage_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSListForm* BSScript_TypeTraits_BGSListForm_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction10_StubHandler_CallStub_BGSTESObjectREFRBindings(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BGSMessage* arg2, BGSLocation* arg3, BGSListForm* arg4, BGSListForm* arg5, bool arg6, bool arg7, bool arg8, bool arg9, bool arg10, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8, class A9, class A10>
class NativeFunction10 {
public:
    virtual ~NativeFunction10() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction10<TESObjectREFR, unsigned int, BGSKeyword*, BGSMessage*, BGSLocation*, BGSListForm*, BGSListForm*, bool, bool, bool, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSKeyword* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    BGSMessage* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_BGSMessage_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    BGSLocation* arg3 = 2 < arStackFrame.size ? BSScript_TypeTraits_BGSLocation_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 2, page), arVM) : nullptr;
    BGSListForm* arg4 = 3 < arStackFrame.size ? BSScript_TypeTraits_BGSListForm_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 3, page), arVM) : nullptr;
    BGSListForm* arg5 = 4 < arStackFrame.size ? BSScript_TypeTraits_BGSListForm_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 4, page), arVM) : nullptr;
    bool arg6 = 5 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 5, page)) : false;
    bool arg7 = 6 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 6, page)) : false;
    bool arg8 = 7 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 7, page)) : false;
    bool arg9 = 8 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 8, page)) : false;
    bool arg10 = 9 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 9, page)) : false;
    return BSScript_NativeFunction10_StubHandler_CallStub_BGSTESObjectREFRBindings(arSelf, callback, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction10_MarshallAndDispatch_BGSTESObjectREFRBindings

// @f4 0x14143d4c0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction10_MarshallAndDispatch_BGSTESObjectREFRBindings_2 {
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSMessage;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSLocation* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSMessage* BSScript_TypeTraits_BGSMessage_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSListForm* BSScript_TypeTraits_BGSListForm_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction10_StubHandler_CallStub_BGSTESObjectREFRBindings_2(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BGSMessage* arg2, BGSLocation* arg3, BGSListForm* arg4, BGSListForm* arg5, bool arg6, bool arg7, bool arg8, bool arg9, bool arg10, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8, class A9, class A10>
class NativeFunction10 {
public:
    virtual ~NativeFunction10() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction10<TESObjectREFR, bool, BGSKeyword*, BGSMessage*, BGSLocation*, BGSListForm*, BGSListForm*, bool, bool, bool, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSKeyword* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    BGSMessage* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_BGSMessage_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    BGSLocation* arg3 = 2 < arStackFrame.size ? BSScript_TypeTraits_BGSLocation_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 2, page), arVM) : nullptr;
    BGSListForm* arg4 = 3 < arStackFrame.size ? BSScript_TypeTraits_BGSListForm_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 3, page), arVM) : nullptr;
    BGSListForm* arg5 = 4 < arStackFrame.size ? BSScript_TypeTraits_BGSListForm_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 4, page), arVM) : nullptr;
    bool arg6 = 5 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 5, page)) : false;
    bool arg7 = 6 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 6, page)) : false;
    bool arg8 = 7 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 7, page)) : false;
    bool arg9 = 8 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 8, page)) : false;
    bool arg10 = 9 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 9, page)) : false;
    return BSScript_NativeFunction10_StubHandler_CallStub_BGSTESObjectREFRBindings_2(arSelf, callback, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction10_MarshallAndDispatch_BGSTESObjectREFRBindings_2

// @f4 0x14143d7b0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction11_MarshallAndDispatch_TESObjectREFR {
class TESObjectREFR;
namespace BSScript {
struct Variable {
  unsigned __int64 type;
  union {
    unsigned __int64 raw;
    float number;
    int integer;
  } value;
};
struct IVirtualMachine;
struct Stack;
struct StackFrame {
  Stack *parent;
  char invocationState[0x30];
  unsigned size;
};
} // namespace BSScript
using BSScript::IVirtualMachine;
using BSScript::Stack;
using BSScript::StackFrame;
using BSScript::Variable;
extern unsigned BSScript_Stack_GetPageForFrame(Stack *, const StackFrame *);
extern Variable *BSScript_Stack_GetStackFrameVariable(Stack *, const StackFrame *, unsigned, unsigned);
extern unsigned BSScript_TypeInfo_GetRawType(const Variable *);
namespace BSScript {
template <class Base, class Result, class A0, class A1, class A2, class A3,
          class A4, class A5, class A6, class A7, class A8, class A9, class A10>
struct NativeFunction11 {
  typedef Result (*Callback)(IVirtualMachine *, unsigned, Base *, A0, A1, A2,
                             A3, A4, A5, A6, A7, A8, A9, A10);
  char functionState[0x50];
  Callback callback;
  bool MarshallAndDispatch(Variable &, IVirtualMachine &, unsigned, Variable &,
                           const StackFrame &) const;
};
} // namespace BSScript
typedef BSScript::NativeFunction11<TESObjectREFR, void, TESObjectREFR *, float,
                                   float, float, float, float, float, float,
                                   float, int, float>
    DispatchFunction;
extern bool BSScript_NativeFunction11_StubHandler_CallStub_TESObjectREFR(Variable &, DispatchFunction::Callback,
                          TESObjectREFR *, float, float, float, float, float,
                          float, float, float, int, float, IVirtualMachine &,
                          unsigned, Variable &);
extern TESObjectREFR *BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(Variable *, IVirtualMachine *);

static inline int readInteger(const Variable *argument) {
  if (BSScript_TypeInfo_GetRawType(argument) == 3)
    return argument->value.integer;
  return 0;
}
static inline float readFloat(const Variable *argument) {
  float value;
  if (BSScript_TypeInfo_GetRawType(argument) == 4)
    value = argument->value.number;
  else
    value = 0.0f;
  return value;
}
static inline float unpack(const StackFrame &frame, unsigned index,
                           unsigned page) {
  return index < frame.size
             ? readFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page))
             : 0.0f;
}
static inline TESObjectREFR *unpackReference(const StackFrame &frame,
                                             unsigned index, unsigned page,
                                             IVirtualMachine &vm) {
  return index < frame.size
             ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page),
                             &vm)
             : 0;
}
// src: RTTI, native dispatch slot 22 of the TESObjectREFR specialization.
template <>
bool DispatchFunction::MarshallAndDispatch(Variable &arSelf, IVirtualMachine &arVM,
                                           unsigned auiStackID, Variable &arRetVal,
                                           const StackFrame &arStackFrame) const {
  unsigned page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
  TESObjectREFR *reference = unpackReference(arStackFrame, 0, page, arVM);
  float first = unpack(arStackFrame, 1, page);
  float second = unpack(arStackFrame, 2, page);
  float third = unpack(arStackFrame, 3, page);
  float fourth = unpack(arStackFrame, 4, page);
  float fifth = unpack(arStackFrame, 5, page);
  float sixth = unpack(arStackFrame, 6, page);
  float seventh = unpack(arStackFrame, 7, page);
  float eighth = unpack(arStackFrame, 8, page);
  int ninth = 9 < arStackFrame.size
                  ? readInteger(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 9, page))
                  : 0;
  float tenth = unpack(arStackFrame, 10, page);
  return BSScript_NativeFunction11_StubHandler_CallStub_TESObjectREFR(arSelf, callback, reference, first, second, third, fourth,
                       fifth, sixth, seventh, eighth, ninth, tenth, arVM, auiStackID,
                       arRetVal);
}
}   // namespace ns_BSScript_NativeFunction11_MarshallAndDispatch_TESObjectREFR

// @f4 0x14143db30  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSMod {
namespace BGSMod {
namespace Attachment {
class Mod;
}
}
namespace GameScript {
class RefrOrInventoryObj;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSMod::Attachment::Mod* BSScript_TypeTraits_BGSMod_Attachment_Mod_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSMod(BSScript::Variable& baseValue, BSScript::NativeFunction1<GameScript::RefrOrInventoryObj, void, BGSMod::Attachment::Mod*>::Callback callback, BGSMod::Attachment::Mod* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSMod_Attachment_Mod_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSMod(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<GameScript::RefrOrInventoryObj, void, BGSMod::Attachment::Mod*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSMod

// @f4 0x14143dbd0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_GameScript_RefrOrInventoryObj_BGSKeyword {
class BGSKeyword;
namespace GameScript {
class RefrOrInventoryObj;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
const BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSTESObjectREFRBindings(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_GameScript_RefrOrInventoryObj_BGSKeyword_0(BSScript::Variable& baseValue, BSScript::NativeFunction1<GameScript::RefrOrInventoryObj, void, const BGSKeyword*>::Callback callback, const BGSKeyword* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSTESObjectREFRBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_GameScript_RefrOrInventoryObj_BGSKeyword_0(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<GameScript::RefrOrInventoryObj, void, const BGSKeyword*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_GameScript_RefrOrInventoryObj_BGSKeyword

// @f4 0x14143dc70  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_GameScript_RefrOrInventoryObj_bool_BGSTESObjectREFRBindings {
namespace GameScript {
class RefrOrInventoryObj;
}

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 5 ? variable->value.raw != 0 : false;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_GameScript_RefrOrInventoryObj_bool_BGSTESObjectREFRBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<GameScript::RefrOrInventoryObj, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_GameScript_RefrOrInventoryObj_bool_BGSTESObjectREFRBindings(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<GameScript::RefrOrInventoryObj, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_GameScript_RefrOrInventoryObj_bool_BGSTESObjectREFRBindings

// @f4 0x14143dd20  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_GameScript_RefrOrInventoryObj_bool_BGSKeyword {
class BGSKeyword;
namespace GameScript {
class RefrOrInventoryObj;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_GameScript_RefrOrInventoryObj_bool_BGSKeyword(BSScript::Variable& baseValue, BSScript::NativeFunction1<GameScript::RefrOrInventoryObj, bool, BGSKeyword*>::Callback callback, BGSKeyword* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_GameScript_RefrOrInventoryObj_bool_BGSKeyword(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<GameScript::RefrOrInventoryObj, bool, BGSKeyword*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_GameScript_RefrOrInventoryObj_bool_BGSKeyword

// @f4 0x14143ddc0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_GameScript_BGSListForm {
class BGSListForm;
namespace GameScript {
class RefrOrInventoryObj;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSListForm* BSScript_TypeTraits_BGSListForm_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_GameScript_RefrOrInventoryObj_BGSListForm(BSScript::Variable& baseValue, BSScript::NativeFunction1<GameScript::RefrOrInventoryObj, bool, BGSListForm*>::Callback callback, BGSListForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSListForm_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_GameScript_RefrOrInventoryObj_BGSListForm(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<GameScript::RefrOrInventoryObj, bool, BGSListForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_GameScript_BGSListForm

// @f4 0x14143de60  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_GameScript_RefrOrInventoryObj_bool_BGSTESObjectREFRBindings_2 {
namespace GameScript {
class RefrOrInventoryObj;
}

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 5 ? variable->value.raw != 0 : false;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_GameScript_RefrOrInventoryObj_bool_BGSTESObjectREFRBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<GameScript::RefrOrInventoryObj, bool, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_GameScript_RefrOrInventoryObj_bool_BGSTESObjectREFRBindings_2(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<GameScript::RefrOrInventoryObj, bool, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_GameScript_RefrOrInventoryObj_bool_BGSTESObjectREFRBindings_2

// @f4 0x14143df10  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_int_BSFixedString {
struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct StackFrame {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t count;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
void atexit_atonexit(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, StackFrame* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, StackFrame* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_int_BSFixedString(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_int(NativeFunctionOwner* owner, void* arSelf, void* arVM, int32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    int32_t value = BSScript_Stack_GetPageForFrame(arStackFrame->object, arStackFrame);
    BSFixedString* name;
    if (arStackFrame->count > 0) {
        name = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->object, arStackFrame, 0, value)));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        name = &BSFixedString_QEmptyString_empty;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_int_BSFixedString(arSelf, owner->handler, name, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_int_BSFixedString

// @f4 0x14143dfe0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_BGSTESObjectREFRBindings {
// Minimal stand-ins for the script VM structures this stub reads.  src: PDB 1.10.155
struct ScriptVariable {
    uint32_t VarType;      // offset 0
    uint32_t pad04;
    int uiValue;           // offset 8
};

struct StackFrame {
    void* rkParent;        // offset 0
    unsigned char pad08[0x30];
    uint32_t uiSize;       // offset 0x38
};

// Callees.  src: PDB 1.10.155
uint32_t BSScript_Stack_GetPageForFrame(void* parent, void* frame);  // BSScript::Stack::GetPageForFrame
ScriptVariable* BSScript_Stack_GetStackFrameVariable(void* parent, void* frame, int index, uint32_t page);  // BSScript::Stack::GetStackFrameVariable
int BSScript_TypeInfo_GetRawType(const void* varType);  // BSScript::TypeInfo::GetRawType
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings(void* arSelf, void* pStub, int uiValue, void* arVM, uint32_t auiStackID, void* arRetVal);  // CallStub

// The bound native function object; its stub pointer lives at 0x50.  src: PDB 1.10.155
struct NativeFunctionBinding {
    unsigned char pad00[0x50];
    void* pStub;           // offset 0x50
};

// BSScript::NativeFunction1<TESObjectREFR,unsigned int,unsigned int>::MarshallAndDispatch  src: PDB 1.10.155
bool BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR(NativeFunctionBinding* self, void* arSelf, void* arVM, uint32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);
    int uiValue;
    if (arStackFrame->uiSize > 0) {
        ScriptVariable* var = BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 0, page);
        if (BSScript_TypeInfo_GetRawType(&var->VarType) == 3) {
            int raw = var->uiValue;
            uiValue = raw < 0 ? 0 : raw;
        } else {
            uiValue = 0;
        }
    } else {
        uiValue = 0;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings(arSelf, self->pStub, uiValue, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_BGSTESObjectREFRBindings

// @f4 0x14143e090  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_TESForm {
class TESForm;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_TESForm_0_BGSTESObjectREFRBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, unsigned int, TESForm*>::Callback callback, TESForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_TESForm_0_BGSTESObjectREFRBindings(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectREFR, unsigned int, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_TESForm

// @f4 0x14143e130  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_float_BSFixedString {
struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct StackFrame {
    void* object;
    uint64_t pPreviousFrame;
    uint64_t pOwningFunction;
    uint64_t pOwningObjectType;
    uint64_t field_20;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t count;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
void atexit_atonexit(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, StackFrame* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, StackFrame* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_float_BSFixedString(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_float(NativeFunctionOwner* owner, void* arSelf, void* arVM, int32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    int32_t value = BSScript_Stack_GetPageForFrame(arStackFrame->object, arStackFrame);
    BSFixedString* name;
    if (arStackFrame->count > 0) {
        name = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->object, arStackFrame, 0, value)));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        name = &BSFixedString_QEmptyString_empty;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_float_BSFixedString(arSelf, owner->handler, name, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_float_BSFixedString

// @f4 0x14143e200  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_float {
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_float_0_BGSTESObjectREFRBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, float, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_float_0_BGSTESObjectREFRBindings(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectREFR, float, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_float

// @f4 0x14143e2a0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_ActorValueInfo {
class TESObjectREFR;
class ActorValueInfo;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
const ActorValueInfo* BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSTESObjectREFRBindings(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_ActorValueInfo(BSScript::Variable& baseValue,
                   BSScript::NativeFunction1<TESObjectREFR, float, const ActorValueInfo*>::Callback callback,
                   const ActorValueInfo* arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSTESObjectREFRBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_ActorValueInfo(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectREFR, float, const ActorValueInfo*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_ActorValueInfo

// @f4 0x14143e340  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_BGSKeyword {
struct Stack;
struct VM;
struct Variable;
struct NativeFunction;
struct StackFrame
{
    Stack* stack;
    StackFrame* previous;
    NativeFunction* function;
    void* objectType;
    uint64_t instruction;
    uint64_t selfValue[2];
    uint32_t argumentCount;
};

typedef void* (*NativeCallback)(VM*, uint32_t, void*, VM*);

struct NativeFunction
{
    const void* dispatch;
    uint64_t functionMetadata[9];
    NativeCallback callback;
    bool BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_BGSKeyword(Variable* self, VM* vm, uint32_t stackId, Variable* result, StackFrame* frame);
};

uint32_t BSScript_Stack_GetPageForFrame(Stack* stack, StackFrame* frame);
Variable* BSScript_Stack_GetStackFrameVariable(Stack* stack, StackFrame* frame, uint32_t argument, uint32_t page);
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(Variable* value, VM* vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BGSKeyword_0(Variable* self, NativeCallback callback, void* argument, VM* vm, uint32_t stackId, Variable* result);

inline void* ReadObjectArgument(StackFrame* frame, VM* vm)
{
    const uint32_t page = BSScript_Stack_GetPageForFrame(frame->stack, frame);
    if (frame->argumentCount > 0)
        return BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(frame->stack, frame, 0, page), vm);
    return 0;
}

bool NativeFunction::BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_BGSKeyword(Variable* arSelf, VM* arVM, uint32_t auiStackID, Variable* arRetVal, StackFrame* arStackFrame)
{
    void* argument = ReadObjectArgument(arStackFrame, arVM);
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BGSKeyword_0(arSelf, callback, argument, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_BGSKeyword

// @f4 0x14143e3e0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_ArrayWrapper_Actor {
class Actor;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

template <class T>
class ArrayWrapper {};

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_ArrayWrapper(BSScript::Variable& baseValue, void* callback, Actor* arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR*>, Actor*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    Actor* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_ArrayWrapper(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_ArrayWrapper_Actor

// @f4 0x14143e480  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_ArrayWrapper_BGSKeyword {
class BGSKeyword;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

template <class T>
class ArrayWrapper {};

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_ArrayWrapper_BGSKeyword(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR*>, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSKeyword* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    return BSScript_NativeFunction1_StubHandler_CallStub_ArrayWrapper_BGSKeyword(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_ArrayWrapper_BGSKeyword

// @f4 0x14143e520  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_BGSTESObjectREFRBindings_2 {
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings_2(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<TESObjectREFR, void, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    uint32_t arg1 = 0 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : 0u;
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings_2(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_BGSTESObjectREFRBindings_2

// @f4 0x14143e5d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_float_MarshallAndDispatch {
class TESObjectREFR;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 4 ? variable->value.f : 0.0f;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_float_0_BGSTESObjectREFRBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_float_0_BGSTESObjectREFRBindings_2(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectREFR, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_float_MarshallAndDispatch

// @f4 0x14143e670  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_BGSTESObjectREFRBindings_3 {
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings_3(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, void, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_0_BGSTESObjectREFRBindings_3(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectREFR, void, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_BGSTESObjectREFRBindings_3

// @f4 0x14143e710  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_Actor_MarshallAndDispatch {
class Actor;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_Actor_0(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, void, Actor*>::Callback callback, Actor* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_Actor_0(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectREFR, void, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_Actor_MarshallAndDispatch

// @f4 0x14143e7b0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_BGSLocation {
// BSScript::TypeTraits<BGSLocation *>::ExtractFromVariable  // src: PDB 1.10.155
__int64 BSScript_TypeTraits_BGSLocation_ExtractFromVariable(__int64 aVariable, __int64 aVM);

// BSScript::NativeFunction1<TESObjectREFR,void,BGSLocation *>::CallStub  // src: PDB 1.10.155
__int64 BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BGSLocation(__int64 aSelf, __int64 pStub, __int64 aArg, __int64 aVM, unsigned int aStackID, __int64 aRetVal);

// BSScript::Stack::GetPageForFrame  // src: PDB 1.10.155
int BSScript_Stack_GetPageForFrame(__int64 aStack, const struct StackFrame *aFrame);

// BSScript::Stack::GetStackFrameVariable  // src: PDB 1.10.155
__int64 BSScript_Stack_GetStackFrameVariable(__int64 aStack, const struct StackFrame *aFrame, int aIndex, int aPage);

struct StackFrame
{
    __int64 rkParent;      // src: PDB 1.10.155
    __int64 pPreviousFrame;
    __int64 pOwningFunction;
    __int64 pOwningObjectType;
    unsigned int uiIP;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int uiSize;
};

struct NativeFunction
{
    __int64 vftable;
    unsigned int uiRefCount;
    unsigned int unk0c;
    __int64 sName;
    __int64 sObjName;
    __int64 sStateName;
    unsigned int kRetType0;
    unsigned int kRetType1;
    unsigned int kRetType2;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    __int64 pStub;         // src: PDB 1.10.155
};

__int64 BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_BGSLocation(NativeFunction *self, __int64 arSelf, __int64 arVM,
                      unsigned int auiStackID, __int64 arRetVal, const StackFrame *arStackFrame)
{
    int page = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);
    __int64 location;
    if (arStackFrame->uiSize > 0)
    {
        __int64 variable = BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 0, page);
        location = BSScript_TypeTraits_BGSLocation_ExtractFromVariable(variable, arVM);
    }
    else
    {
        location = 0;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BGSLocation(arSelf, self->pStub, location, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_BGSLocation

// @f4 0x14143e850  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSMessage {
struct VirtualMachine;
struct Variable;
struct BGSMessage;
struct TESObjectREFR;
struct StackFrameOwner;

// Script stack frame: owner at 0x00, argument count at 0x38.
struct StackFrame
{
    StackFrameOwner* owner;
    uint8_t pad08[0x30];
    uint32_t argumentCount;  // 0x38
};

typedef void (*MessageFunction)(TESObjectREFR* self, BGSMessage* message);

uint32_t BSScript_Stack_GetPageForFrame(StackFrameOwner* owner, StackFrame* frame);
Variable* BSScript_Stack_GetStackFrameVariable(StackFrameOwner* owner, StackFrame* frame, uint32_t index, uint32_t pageHint);
BGSMessage* BSScript_TypeTraits_BGSMessage_ExtractFromVariable(Variable* variable, VirtualMachine* vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSMessage(void* result, MessageFunction function, BGSMessage* message, VirtualMachine* vm, uint32_t stackId,
                   void* self);

// Native script function taking one BGSMessage argument.
struct MessageNativeFunction
{
    uint8_t header[0x50];
    MessageFunction function;  // 0x50

    bool BSScript_NativeFunction1_MarshallAndDispatch_BGSMessage(void* result, VirtualMachine* vm, uint32_t stackId, void* self, StackFrame* frame);
};

// Unpacks the message argument from the frame (null when absent) and calls the native function.
bool MessageNativeFunction::BSScript_NativeFunction1_MarshallAndDispatch_BGSMessage(void* arSelf, VirtualMachine* arVM, uint32_t auiStackID, void* arRetVal,
                                          StackFrame* arStackFrame)
{
    uint32_t pageHint = BSScript_Stack_GetPageForFrame(arStackFrame->owner, arStackFrame);
    BGSMessage* message;
    if (arStackFrame->argumentCount > 0)
        message = BSScript_TypeTraits_BGSMessage_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame->owner, arStackFrame, 0, pageHint), arVM);
    else
        message = 0;
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSMessage(arSelf, function, message, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSMessage

// @f4 0x14143e8f0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_TESForm_MarshallAndDispatch {
class TESForm;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_TESForm_0_BGSTESObjectREFRBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, void, TESForm*>::Callback callback, TESForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_TESForm_0_BGSTESObjectREFRBindings_2(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectREFR, void, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_TESForm_MarshallAndDispatch

// @f4 0x14143e990  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_bool_MarshallAndDispatch {
class TESObjectREFR;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 5 ? variable->value.raw != 0 : false;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectREFR, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_void_bool_MarshallAndDispatch

// @f4 0x14143ea40  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_bool_BSFixedString {
struct NativeFunctionOwner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* handler;
};

struct StackFrame {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t uiSize;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
void atexit_atonexit(void (*function)());
int32_t BSScript_Stack_GetPageForFrame(void* object, StackFrame* block);
void* BSScript_Stack_GetStackFrameVariable(void* object, StackFrame* block, int32_t zero, int32_t value);
void* BSScript_Variable_AsStringReference(void* object);
uint64_t BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BSFixedString(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_bool(NativeFunctionOwner* owner, void* arSelf, void* arVM, int32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    int32_t value = BSScript_Stack_GetPageForFrame(arStackFrame->object, arStackFrame);
    BSFixedString* name;
    if (arStackFrame->uiSize > 0) {
        name = static_cast<BSFixedString*>(BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->object, arStackFrame, 0, value)));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        name = &BSFixedString_QEmptyString_empty;
    }
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BSFixedString(arSelf, owner->handler, name, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_bool_BSFixedString

// @f4 0x14143eb10  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_float_MarshallAndDispatch {
struct ScriptFrame;
struct ScriptTarget;
struct ScriptReference;
struct ScriptResult;

struct ScriptVariable
{
    uint32_t type;
    uint32_t data_fValue;
    float floatValue;
};

struct StackFrame
{
    ScriptFrame* frame;
    uint8_t unk08[0x30];
    uint32_t argumentCount;
};

struct NativeFunctionState
{
    uint8_t unk00[0x50];
    ScriptTarget* target;
};

uint32_t BSScript_Stack_GetPageForFrame(ScriptFrame* frame, StackFrame* stack);
ScriptVariable* BSScript_Stack_GetStackFrameVariable(ScriptFrame* frame, StackFrame* stack, uint32_t flags, uint32_t index);
uint32_t BSScript_TypeInfo_GetRawType(ScriptVariable* variable);
ScriptResult* BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_float(ScriptReference* self, ScriptTarget* target, float amount, void* extra,
                            uint32_t selector, void* context);

inline float ReadFloatArgument(StackFrame* stack, uint32_t index)
{
    if (stack->argumentCount > 0)
    {
        ScriptVariable* variable = BSScript_Stack_GetStackFrameVariable(stack->frame, stack, 0, index);
        if (BSScript_TypeInfo_GetRawType(variable) == 4)
            return variable->floatValue;
    }
    return 0.0f;
}

ScriptResult* BSScript_NativeFunction1_TESObjectREFR_bool_float_MarshallAndDispatch(NativeFunctionState* state, ScriptReference* arSelf, void* arVM, uint32_t auiStackID,
                            void* arRetVal, StackFrame* arStackFrame)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(arStackFrame->frame, arStackFrame);
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_float(arSelf, state->target, ReadFloatArgument(arStackFrame, index), arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_float_MarshallAndDispatch

// @f4 0x14143ebb0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_bool {
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, bool, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_2(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectREFR, bool, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_TESObjectREFR_bool

// @f4 0x14143ec50  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_Actor_MarshallAndDispatch {
class Actor;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_Actor(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, bool, Actor*>::Callback callback, Actor* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_Actor(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectREFR, bool, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_Actor_MarshallAndDispatch

// @f4 0x14143ecf0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_bool_BGSKeyword {
class BGSKeyword;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_BGSKeyword(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, bool, BGSKeyword*>::Callback callback, BGSKeyword* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_BGSKeyword(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectREFR, bool, BGSKeyword*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_bool_BGSKeyword

// @f4 0x14143ed90  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_bool_BGSLocationRefType {
class BGSLocationRefType;
class TESObjectREFR;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSLocationRefType* BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BGSLocationRefType(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, bool, BGSLocationRefType*>::Callback callback, BGSLocationRefType* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_BGSLocationRefType(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectREFR, bool, BGSLocationRefType*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_bool_BGSLocationRefType

// @f4 0x14143ee30  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_bool_MarshallAndDispatch {
class TESObjectREFR;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == 5 ? variable->value.raw != 0 : false;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_3(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, bool, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    A1 arg1 = 0 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_3(arSelf, callback, arg1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<TESObjectREFR, bool, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESObjectREFR_bool_bool_MarshallAndDispatch

// @f4 0x14143eee0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_GameScript_RefrOrInventoryObj_TESForm {

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        uint32_t uintVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;

    uint32_t GetSize() const { return size; }
    void* GetParent() const { return parent; }
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t __fastcall BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
Variable* __fastcall BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
const BSFixedString* __fastcall BSScript_Variable_AsStringReference(const Variable* var);
void __fastcall BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int __fastcall atexit_atonexit(void (*fn)());
void* __fastcall BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(const Variable* var, void* vm);
bool __fastcall BSScript_NativeFunction2_StubHandler_CallStub_GameScript_RefrOrInventoryObj_TESForm(Variable* self, void* callback, const BSFixedString* a0, void* a1, void* vm, uint32_t stackId, Variable* outResult);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern void (*atexit_BSFixedString_QEmptyString_empty)();
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x14143eee0
bool NativeFunction::MarshallAndDispatch(
    Variable& arSelf,
    void* arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(arStackFrame.GetParent(), &arStackFrame);

    const BSFixedString* a0;
    if (0 < arStackFrame.GetSize()) {
        a0 = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 0, baseIdx));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
            atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty));
        }
        a0 = &BSFixedString_QEmptyString_empty;
    }

    void* a1;
    if (1 < arStackFrame.GetSize()) {
        a1 = BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 1, baseIdx), arVM);
    } else {
        a1 = 0;
    }

    return BSScript_NativeFunction2_StubHandler_CallStub_GameScript_RefrOrInventoryObj_TESForm(&arSelf, this->callback, a0, a1, arVM, auiStackID, &arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_GameScript_RefrOrInventoryObj_TESForm

// @f4 0x14143eff0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_GameScript_RefrOrInventoryObj_Actor_float {
class Actor;

namespace GameScript {
    class RefrOrInventoryObj;
} // namespace GameScript

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_GameScript_RefrOrInventoryObj_float(BSScript::Variable& baseValue, void* callback, Actor* arg1, float arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 4 ? v->value.f : 0.0f;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<GameScript::RefrOrInventoryObj, void, Actor*, float>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    Actor* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    float arg2 = 1 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0.0f;
    return BSScript_NativeFunction2_StubHandler_CallStub_GameScript_RefrOrInventoryObj_float(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_GameScript_RefrOrInventoryObj_Actor_float

// @f4 0x14143f0e0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_GameScript_RefrOrInventoryObj_Actor_bool {
class Actor;

namespace GameScript {
    class RefrOrInventoryObj;
} // namespace GameScript

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_GameScript_RefrOrInventoryObj_Actor(BSScript::Variable& baseValue, void* callback, Actor* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<GameScript::RefrOrInventoryObj, void, Actor*, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    Actor* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    bool arg2 = 1 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_GameScript_RefrOrInventoryObj_Actor(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_GameScript_RefrOrInventoryObj_Actor_bool

// @f4 0x14143f1d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESFaction {
class TESFaction;

namespace GameScript {
    class RefrOrInventoryObj;
} // namespace GameScript

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESFaction* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_GameScript_TESFaction(BSScript::Variable& baseValue, void* callback, TESFaction* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<GameScript::RefrOrInventoryObj, void, TESFaction*, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESFaction* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESFaction_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    bool arg2 = 1 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_GameScript_TESFaction(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESFaction

// @f4 0x14143f2c0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESNPC {
class TESNPC;

namespace GameScript {
    class RefrOrInventoryObj;
} // namespace GameScript

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESNPC* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_GameScript_TESNPC(BSScript::Variable& baseValue, void* callback, TESNPC* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<GameScript::RefrOrInventoryObj, void, TESNPC*, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESNPC* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESNPC_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    bool arg2 = 1 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_GameScript_TESNPC(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESNPC

// @f4 0x14143f3b0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_GameScript_BGSMod_Attachment_Mod {
namespace BGSMod {
namespace Attachment {
    class Mod;
} // namespace Attachment
} // namespace BGSMod

namespace GameScript {
    class RefrOrInventoryObj;
} // namespace GameScript

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
BGSMod::Attachment::Mod* BSScript_TypeTraits_BGSMod_Attachment_Mod_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_GameScript_BGSMod_Attachment_Mod(BSScript::Variable& baseValue, void* callback, BGSMod::Attachment::Mod* arg1, unsigned int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<GameScript::RefrOrInventoryObj, bool, BGSMod::Attachment::Mod*, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSMod::Attachment::Mod* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSMod_Attachment_Mod_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    uint32_t arg2 = 1 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0u;
    return BSScript_NativeFunction2_StubHandler_CallStub_GameScript_BGSMod_Attachment_Mod(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_GameScript_BGSMod_Attachment_Mod

// @f4 0x14143f4a0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_int_BGSKeyword {
class BGSKeyword;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_int_BGSKeyword(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BGSKeyword* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, int, BGSKeyword*, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSKeyword* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    BGSKeyword* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_int_BGSKeyword(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_int_BGSKeyword

// @f4 0x14143f580  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_BGSKeyword_BGSTESObjectREFRBindings {
class BGSKeyword;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BGSKeyword_0_BGSTESObjectREFRBindings(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, unsigned int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, unsigned int, BGSKeyword*, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSKeyword* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    uint32_t arg2 = 1 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0u;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BGSKeyword_0_BGSTESObjectREFRBindings(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_BGSKeyword_BGSTESObjectREFRBindings

// @f4 0x14143f670  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_BGSKeyword_BGSTESObjectREFRBindings_2 {
class BGSKeyword;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BGSKeyword_0_BGSTESObjectREFRBindings_2(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BGSKeyword* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    if (BSScript_TypeInfo_GetRawType(v) != 3) {
        return 0;
    }
    int32_t i = v->value.i;
    return i < 0 ? 0u : static_cast<uint32_t>(i);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, TESObjectREFR*, unsigned int, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    uint32_t arg1 = 0 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page)) : 0u;
    BGSKeyword* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BGSKeyword_0_BGSTESObjectREFRBindings_2(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_BGSKeyword_BGSTESObjectREFRBindings_2

// @f4 0x14143f760  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_ArrayWrapper_float {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, Base*, A1, A2);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x14143f760
template <>
bool NativeFunction2<TESObjectREFR, ArrayWrapper<float>, float, float >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    float arg1 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    return StubHandler<ArrayWrapper<float>, float, float, 0, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_ArrayWrapper_float

// @f4 0x14143f880  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_ArrayWrapper_Actor_BGSKeyword {
class Actor;
class BGSKeyword;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

template <class T>
class ArrayWrapper {};

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_ArrayWrapper_Actor_BGSKeyword(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BGSKeyword* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<Actor*>, BGSKeyword*, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSKeyword* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    BGSKeyword* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_ArrayWrapper_Actor_BGSKeyword(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_ArrayWrapper_Actor_BGSKeyword

// @f4 0x14143f960  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_ArrayWrapper_BGSKeyword_BGSTESObjectREFRBindings {
class BGSKeyword;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

template <class T>
class ArrayWrapper {};

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_ArrayWrapper_BGSKeyword_BGSTESObjectREFRBindings(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, unsigned int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR*>, BGSKeyword*, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSKeyword* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    uint32_t arg2 = 1 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0u;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_ArrayWrapper_BGSKeyword_BGSTESObjectREFRBindings(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_ArrayWrapper_BGSKeyword_BGSTESObjectREFRBindings

// @f4 0x14143fa50  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_ArrayWrapper_BGSKeyword_BGSTESObjectREFRBindings_2 {
class BGSKeyword;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

template <class T>
class ArrayWrapper {};

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_ArrayWrapper_BGSKeyword_BGSTESObjectREFRBindings_2(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BGSKeyword* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR*>, BGSKeyword*, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSKeyword* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    BGSKeyword* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_ArrayWrapper_BGSKeyword_BGSTESObjectREFRBindings_2(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_ArrayWrapper_BGSKeyword_BGSTESObjectREFRBindings_2

// @f4 0x14143fb30  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_ArrayWrapper_TESForm {
class TESForm;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

template <class T>
class ArrayWrapper {};

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_ArrayWrapper_TESForm(BSScript::Variable& baseValue, void* callback, TESForm* arg1, float arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 4 ? v->value.f : 0.0f;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR*>, TESForm*, float>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESForm* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    float arg2 = 1 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0.0f;
    return BSScript_NativeFunction2_StubHandler_CallStub_ArrayWrapper_TESForm(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_ArrayWrapper_TESForm

// @f4 0x14143fc20  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_ArrayWrapper_ActorValueInfo {
class ActorValueInfo;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

template <class T>
class ArrayWrapper {};

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
const ActorValueInfo* BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSTESObjectREFRBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_ArrayWrapper_ActorValueInfo(BSScript::Variable& baseValue, void* callback, const ActorValueInfo* arg1, unsigned int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, BSScript::ArrayWrapper<TESObjectREFR*>, const ActorValueInfo*, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    const ActorValueInfo* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSTESObjectREFRBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    uint32_t arg2 = 1 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0u;
    return BSScript_NativeFunction2_StubHandler_CallStub_ArrayWrapper_ActorValueInfo(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_ArrayWrapper_ActorValueInfo

// @f4 0x14143fd10  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_BSFixedString {
// A script function written against the native-function template: it is handed the caller's
// argument block, reads the two interned names the script passed, and invokes the function it
// wraps with them.  A name the caller left out reads as the shared empty name, not as null.
class StringTable;    // the caller's interned-string table; only passed to the accessors
class ScriptValue;    // one argument slot; this function only ever moves the pointer around

struct StackFrame
{
    StringTable* strings;         // 0x00
    char pad0008[0x30];           // 0x08
    unsigned int argumentCount;   // 0x38
};

// What this handler wraps.  Only the function pointer is read here.
struct NativeFunctionHandler
{
    char pad0000[0x50];           // 0x00
    void* function;               // 0x50
};

extern "C" {

// The empty name, interned once for the process; the flag is set before it is built, and the
// build is registered to be undone on the way out.
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* text);   // intern a name
void atexit_BSFixedString_QEmptyString_empty();                                                 // lets go of that name
void atexit_atonexit(void (*cleanup)());                                // run cleanup at exit

unsigned int BSScript_Stack_GetPageForFrame(StringTable* strings, const void* text);
ScriptValue* BSScript_Stack_GetStackFrameVariable(StringTable* strings, const void* text, unsigned int argument,
                           unsigned int pool);
const BSFixedString* BSScript_Variable_AsStringReference(ScriptValue* value);

void BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BSFixedString(void* caller, void* function, const BSFixedString* firstName,
                   const BSFixedString* secondName, void* argumentBlock,
                   unsigned int argumentCount, void* result);
}

void BSScript_NativeFunction2_MarshallAndDispatch_BGSUtilityBindings(NativeFunctionHandler* self, void* arSelf, void* arVM,
                   unsigned int auiStackID, void* arRetVal, const StackFrame* arStackFrame)
{
    const BSFixedString* firstName;
    const BSFixedString* secondName;
    unsigned int pool = BSScript_Stack_GetPageForFrame(arStackFrame->strings, arStackFrame);

    if (arStackFrame->argumentCount > 0)
    {
        firstName = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->strings, arStackFrame, 0, pool));
    }
    else
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        firstName = &BSFixedString_QEmptyString_empty;
    }

    if (arStackFrame->argumentCount > 1)
    {
        secondName = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->strings, arStackFrame, 1, pool));
    }
    else
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        secondName = &BSFixedString_QEmptyString_empty;
    }

    BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BSFixedString(arSelf, self->function, firstName, secondName, arVM, auiStackID,
                  arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_BSFixedString

// @f4 0x14143fe50  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BSFixedString_int {
struct StackFrame
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t count;
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

struct Item
{
    uint64_t unk00;
    uint32_t value;
};

extern "C" uint8_t BSFixedString_QEmptyString_empty;
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" char str_empty;
extern "C" uint8_t atexit_BSFixedString_QEmptyString_empty_address;

uint32_t BSScript_Stack_GetPageForFrame(void* table, StackFrame* context);
void* BSScript_Stack_GetStackFrameVariable(void* table, StackFrame* context, uint32_t slot, uint32_t index);
void* BSScript_Variable_AsStringReference(void* item);
void BSFixedString_ctor_char(void* string, const char* text);
void atexit_atonexit(void* registry);
uint32_t BSScript_TypeInfo_GetRawType(void* item);
uint64_t BSScript_NativeFunction2_StubHandler_CallStub_BSFixedString_int(void* target, void* field, void* name, uint32_t extra, void* mid, uint32_t flags, void* stackArg);

uint64_t BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_int(Source* source, void* arSelf, void* arVM, uint32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(arStackFrame->unk00, arStackFrame);
    void* name;

    if (arStackFrame->count > 0)
    {
        void* item = BSScript_Stack_GetStackFrameVariable(arStackFrame->unk00, arStackFrame, 0, index);
        name = BSScript_Variable_AsStringReference(item);
    }
    else
    {
        uint32_t initFlags = BSFixedString_QEmptyString_local_static_guard;
        name = &BSFixedString_QEmptyString_empty;
        if ((initFlags & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = initFlags | 1;
            BSFixedString_ctor_char(name, &str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
        }
    }

    uint32_t extra;
    if (arStackFrame->count > 1)
    {
        void* item = BSScript_Stack_GetStackFrameVariable(arStackFrame->unk00, arStackFrame, 1, index);
        extra = (BSScript_TypeInfo_GetRawType(item) == 3) ? ((Item*)item)->value : 0;
    }
    else
    {
        extra = 0;
    }

    return BSScript_NativeFunction2_StubHandler_CallStub_BSFixedString_int(arSelf, source->unk50, name, extra, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BSFixedString_int

// @f4 0x14143ff60  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BSFixedString_float {
struct Source
{
    uint8_t unk00[0x50];     
    void* unk50;             
};

struct StackFrame
{
    void* reader;            
    uint8_t unk08[0x30];     
    uint32_t count;          
};

struct ValueEntry
{
    uint64_t unk00;          
    float number;            
};

extern "C" BSFixedString BSFixedString_QEmptyString_empty;
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" const char str_empty[];
extern "C" void* atexit_BSFixedString_QEmptyString_empty_address;

extern "C" uint32_t BSScript_Stack_GetPageForFrame(void* reader, StackFrame* record);
extern "C" void* BSScript_Stack_GetStackFrameVariable(void* reader, StackFrame* record, uint32_t flag, uint32_t index);
extern "C" BSFixedString* BSScript_Variable_AsStringReference(void* value);
extern "C" int BSScript_TypeInfo_GetRawType(void* value);
extern "C" void atexit_atonexit(void** target);
extern "C" void BSFixedString_ctor_char(BSFixedString* self, const char* text);
extern "C" uint64_t BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BSFixedString_float(void* target, void* field, BSFixedString* name, float number, void* context, uint32_t flags, void* extra);

uint64_t BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_float(Source* source, void* arSelf, void* arVM, uint32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(arStackFrame->reader, arStackFrame);

    BSFixedString* name;
    if (arStackFrame->count > 0)
    {
        name = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->reader, arStackFrame, 0, index));
    }
    else
    {
        uint32_t guard = BSFixedString_QEmptyString_local_static_guard;
        name = &BSFixedString_QEmptyString_empty;
        if ((guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = guard | 1;
            BSFixedString_ctor_char(name, str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
        }
    }

    float number;
    if (arStackFrame->count > 1)
    {
        void* value = BSScript_Stack_GetStackFrameVariable(arStackFrame->reader, arStackFrame, 1, index);
        number = (BSScript_TypeInfo_GetRawType(value) == 4) ? ((ValueEntry*)value)->number : 0.0f;
    }
    else
    {
        number = 0.0f;
    }

    return BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BSFixedString_float(arSelf, source->unk50, name, number, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BSFixedString_float

// @f4 0x141440070  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BSFixedString_bool {

struct Item {
    void* unk00;
    void* unk08;
};

struct StackFrame {
    void* unk00;
    uint8_t unk08[0x30];
    uint32_t unk38;
};

struct Source {
    uint8_t unk00[0x50];
    void* unk50;
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
extern char atexit_BSFixedString_QEmptyString_empty_address;

void BSFixedString_ctor_char(BSFixedString* self, const char* text);
uint32_t BSScript_Stack_GetPageForFrame(void* obj, StackFrame* container);
Item* BSScript_Stack_GetStackFrameVariable(void* obj, StackFrame* container, uint32_t which, uint32_t index);
BSFixedString* BSScript_Variable_AsStringReference(Item* item);
void atexit_atonexit(void* obj);
uint32_t BSScript_TypeInfo_GetRawType(Item* item);
void BSScript_NativeFunction2_StubHandler_CallStub_BSFixedString_bool(void* a, void* b, BSFixedString* name, bool flag, void* c, uint32_t d, void* e);

void BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_BSFixedString_bool(Source* source, void* arSelf, void* arVM, uint32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    uint32_t index = BSScript_Stack_GetPageForFrame(arStackFrame->unk00, arStackFrame);

    BSFixedString* name;
    if (arStackFrame->unk38 > 0)
    {
        name = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->unk00, arStackFrame, 0, index));
    }
    else
    {
        name = &BSFixedString_QEmptyString_empty;
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
        }
    }

    bool flag;
    if (arStackFrame->unk38 > 1)
    {
        Item* item = BSScript_Stack_GetStackFrameVariable(arStackFrame->unk00, arStackFrame, 1, index);
        if (BSScript_TypeInfo_GetRawType(item) == 5)
            flag = item->unk08 != 0;
        else
            flag = false;
    }
    else
        flag = false;

    BSScript_NativeFunction2_StubHandler_CallStub_BSFixedString_bool(arSelf, source->unk50, name, flag, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BSFixedString_bool

// @f4 0x141440190  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_float {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, Base*, A1, A2);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x141440190
template <>
bool NativeFunction2<TESObjectREFR, void, float, float >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    float arg1 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    return StubHandler<void, float, float, 0, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_float

// @f4 0x1414402b0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_BGSKeyword_BGSTESObjectREFRBindings_3 {
class BGSKeyword;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BGSKeyword_0_BGSTESObjectREFRBindings_3(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, BGSKeyword* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, void, TESObjectREFR*, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESObjectREFR* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    BGSKeyword* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_BGSKeyword_0_BGSTESObjectREFRBindings_3(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_BGSKeyword_BGSTESObjectREFRBindings_3

// @f4 0x141440390  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_bool_BGSTESObjectREFRBindings {
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, void, TESObjectREFR*, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESObjectREFR* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    bool arg2 = 1 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_bool_BGSTESObjectREFRBindings

// @f4 0x141440480  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_Actor {
class Actor;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_Actor(BSScript::Variable& baseValue, void* callback, Actor* arg1, unsigned int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, void, Actor*, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    Actor* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    uint32_t arg2 = 1 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0u;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_Actor(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_Actor

// @f4 0x141440570  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSKeyword_bool {
class BGSKeyword;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSKeyword_bool(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, void, BGSKeyword*, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSKeyword* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    bool arg2 = 1 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSKeyword_bool(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSKeyword_bool

// @f4 0x141440660  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSLocationRefType {
class BGSLocation;
class BGSLocationRefType;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSLocation* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSLocationRefType* BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSLocationRefType(BSScript::Variable& baseValue, void* callback, BGSLocation* arg1, BGSLocationRefType* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, void, BGSLocation*, BGSLocationRefType*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSLocation* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSLocation_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    BGSLocationRefType* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSLocationRefType(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSLocationRefType

// @f4 0x141440740  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_TESForm_BGSMod {
class TESForm;
class TESObjectREFR;

namespace BGSMod {
namespace Attachment {
    class Mod;
} // namespace Attachment
} // namespace BGSMod

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSMod::Attachment::Mod* BSScript_TypeTraits_BGSMod_Attachment_Mod_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_TESForm_BGSMod(BSScript::Variable& baseValue, void* callback, TESForm* arg1, BGSMod::Attachment::Mod* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, void, TESForm*, BGSMod::Attachment::Mod*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESForm* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    BGSMod::Attachment::Mod* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_BGSMod_Attachment_Mod_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_TESForm_BGSMod(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_TESForm_BGSMod

// @f4 0x141440820  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_ActorValueInfo_float {
class ActorValueInfo;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
const ActorValueInfo* BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSTESObjectREFRBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_ActorValueInfo_float(BSScript::Variable& baseValue, void* callback, const ActorValueInfo* arg1, float arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 4 ? v->value.f : 0.0f;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, void, const ActorValueInfo*, float>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    const ActorValueInfo* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_ActorValueInfo_ExtractFromVariable_BGSTESObjectREFRBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    float arg2 = 1 < arStackFrame.size ? UnpackFloat(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0.0f;
    return BSScript_NativeFunction2_StubHandler_CallStub_ActorValueInfo_float(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_ActorValueInfo_float

// @f4 0x141440910  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_TESForm {
class TESForm;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
const TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSTESObjectREFRBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_TESForm(BSScript::Variable& baseValue, void* callback, const TESForm* arg1, unsigned int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, void, const TESForm*, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    const TESForm* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSTESObjectREFRBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    uint32_t arg2 = 1 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0u;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_TESForm(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_TESForm

// @f4 0x141440a00  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_bool_BGSTESObjectREFRBindings_2 {
// BSScript::TypeInfo  // src: PDB 1.10.155
struct TypeInfo
{
    uint64_t uData;
};

// BSScript::Variable  // src: PDB 1.10.155
struct Variable
{
    TypeInfo VarType;
    uint64_t uiValue;
};

// BSScript::StackFrame  // src: PDB 1.10.155
struct StackFrame
{
    uint64_t rkParent;
    uint8_t unk08[0x30];
    uint32_t uiSize;
};

// BSScript::NativeFunction2<TESObjectREFR,void,bool,bool>  // src: PDB 1.10.155
struct NativeFunction
{
    uint8_t unk00[0x50];
    const void* pStub;
};

// BSScript::TypeInfo::GetRawType  // src: PDB 1.10.155
uint32_t BSScript_TypeInfo_GetRawType(const TypeInfo* apVarType);

// BSScript::NativeFunction2<TESObjectREFR,void,bool,bool>::StubHandler<...>::CallStub  // src: PDB 1.10.155
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_2(Variable* arSelf, const void* apStub, bool aArg1, bool aArg2, uint64_t arVM, uint32_t auiStackID, Variable* arRetVal);

// BSScript::Stack::GetPageForFrame  // src: PDB 1.10.155
uint32_t BSScript_Stack_GetPageForFrame(uint64_t aParent, const StackFrame* arStackFrame);

// BSScript::Stack::GetStackFrameVariable  // src: PDB 1.10.155
Variable* BSScript_Stack_GetStackFrameVariable(uint64_t aParent, const StackFrame* arStackFrame, uint32_t auiIndex, uint32_t auiPageHint);

// BSScript::NativeFunction2<TESObjectREFR,void,bool,bool>::MarshallAndDispatch  // src: PDB 1.10.155
bool BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_bool_BGSTESObjectREFRBindings(NativeFunction* pThis, Variable* arSelf, uint64_t arVM, uint32_t auiStackID, Variable* arRetVal, const StackFrame* arStackFrame)
{
    uint32_t uiPage = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);

    Variable* firstArg;
    bool bArg1;
    if (arStackFrame->uiSize > 0
        && (firstArg = BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 0, uiPage),
            BSScript_TypeInfo_GetRawType(&firstArg->VarType) == 5))
    {
        bArg1 = firstArg->uiValue != 0;
    }
    else
    {
        bArg1 = false;
    }

    Variable* secondArg;
    bool bArg2;
    if (arStackFrame->uiSize > 1
        && (secondArg = BSScript_Stack_GetStackFrameVariable(arStackFrame->rkParent, arStackFrame, 1, uiPage),
            BSScript_TypeInfo_GetRawType(&secondArg->VarType) == 5))
    {
        bArg2 = secondArg->uiValue != 0;
    }
    else
    {
        bArg2 = false;
    }

    return BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_2(arSelf, pThis->pStub, bArg1, bArg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_bool_BGSTESObjectREFRBindings_2

// @f4 0x141440b00  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_bool_BSFixedString {
// A script function written against the native-function template: it is handed the caller's
// argument block, reads the two interned names the script passed, and invokes the function it
// wraps with them.  A name the caller left out reads as the shared empty name, not as null.
class StringTable;    // the caller's interned-string table; only passed to the accessors
class ScriptValue;    // one argument slot; this function only ever moves the pointer around

struct StackFrame
{
    StringTable* strings;         // 0x00
    char pad0008[0x30];           // 0x08
    unsigned int argumentCount;   // 0x38
};

// What this handler wraps.  Only the function pointer is read here.
struct NativeFunctionHandler
{
    char pad0000[0x50];           // 0x00
    void* function;               // 0x50
};

extern "C" {

// The empty name, interned once for the process; the flag is set before it is built, and the
// build is registered to be undone on the way out.
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
BSFixedString* BSFixedString_ctor_char(BSFixedString* self, const char* text);   // intern a name
void atexit_BSFixedString_QEmptyString_empty();                                                 // lets go of that name
void atexit_atonexit(void (*cleanup)());                                // run cleanup at exit

unsigned int BSScript_Stack_GetPageForFrame(StringTable* strings, const void* text);
ScriptValue* BSScript_Stack_GetStackFrameVariable(StringTable* strings, const void* text, unsigned int argument,
                           unsigned int pool);
const BSFixedString* BSScript_Variable_AsStringReference(ScriptValue* value);

void BSScript_NativeFunction2_StubHandler_CallStub_bool_BSFixedString(void* caller, void* function, const BSFixedString* firstName,
                   const BSFixedString* secondName, void* argumentBlock,
                   unsigned int argumentCount, void* result);
}

void BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_bool_BSFixedString(NativeFunctionHandler* self, void* arSelf, void* arVM,
                   unsigned int auiStackID, void* arRetVal, const StackFrame* arStackFrame)
{
    const BSFixedString* firstName;
    const BSFixedString* secondName;
    unsigned int pool = BSScript_Stack_GetPageForFrame(arStackFrame->strings, arStackFrame);

    if (arStackFrame->argumentCount > 0)
    {
        firstName = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->strings, arStackFrame, 0, pool));
    }
    else
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        firstName = &BSFixedString_QEmptyString_empty;
    }

    if (arStackFrame->argumentCount > 1)
    {
        secondName = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame->strings, arStackFrame, 1, pool));
    }
    else
    {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        secondName = &BSFixedString_QEmptyString_empty;
    }

    BSScript_NativeFunction2_StubHandler_CallStub_bool_BSFixedString(arSelf, self->function, firstName, secondName, arVM, auiStackID,
                  arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_bool_BSFixedString

// @f4 0x141440c40  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_bool_BGSTESObjectREFRBindings_3 {
struct Stack;
struct VirtualMachine;
struct BoundObject;

struct ScriptVariable {
    uint64_t type;
    union {
        uint64_t payload;
        int32_t integer;
    };
};

struct StackFrame {
    Stack* stack;
    uint64_t frameState[6];
    uint32_t argumentCount;
};

typedef bool (*NativeCallback)(VirtualMachine*, uint32_t, BoundObject*, int32_t, bool);

struct NativeFunction {
    uint64_t metadata[10];
    NativeCallback callback;

    bool BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_bool_BGSTESObjectREFRBindings_2(ScriptVariable* self, VirtualMachine* vm, uint32_t stackId,
                       ScriptVariable* result, StackFrame* frame);
};

uint32_t BSScript_Stack_GetPageForFrame(Stack*, StackFrame*);
ScriptVariable* BSScript_Stack_GetStackFrameVariable(Stack*, StackFrame*, uint32_t argument, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(ScriptVariable*);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_3(ScriptVariable* self, NativeCallback callback, int32_t count, bool enabled,
                   VirtualMachine* vm, uint32_t stackId, ScriptVariable* result);

inline int32_t ReadCountArgument(StackFrame* frame, uint32_t page)
{
    if (frame->argumentCount > 0) {
        ScriptVariable* value = BSScript_Stack_GetStackFrameVariable(frame->stack, frame, 0, page);
        if (BSScript_TypeInfo_GetRawType(value) == 3)
            return value->integer < 0 ? 0 : value->integer;
    }
    return 0;
}

inline bool ReadEnabledArgument(StackFrame* frame, uint32_t page)
{
    if (frame->argumentCount > 1) {
        ScriptVariable* value = BSScript_Stack_GetStackFrameVariable(frame->stack, frame, 1, page);
        if (BSScript_TypeInfo_GetRawType(value) == 5)
            return value->payload != 0;
    }
    return false;
}

bool NativeFunction::BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_bool_BGSTESObjectREFRBindings_2(ScriptVariable* arSelf, VirtualMachine* arVM, uint32_t auiStackID,
                                   ScriptVariable* arRetVal, StackFrame* arStackFrame)
{
    const uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame->stack, arStackFrame);
    int32_t count;
    if (arStackFrame->argumentCount > 0) {
        ScriptVariable* value = BSScript_Stack_GetStackFrameVariable(arStackFrame->stack, arStackFrame, 0, page);
        if (BSScript_TypeInfo_GetRawType(value) == 3) {
            count = value->integer < 0 ? 0 : value->integer;
        } else {
            count = 0;
        }
    } else {
        count = 0;
    }
    bool enabled = ReadEnabledArgument(arStackFrame, page);
    return BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_3(arSelf, callback, count, enabled, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_bool_BGSTESObjectREFRBindings_3

// @f4 0x141440d40  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_bool_BGSTESObjectREFRBindings_4 {
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_4(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, bool, TESObjectREFR*, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESObjectREFR* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    bool arg2 = 1 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : false;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_0_BGSTESObjectREFRBindings_4(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_bool_BGSTESObjectREFRBindings_4

// @f4 0x141440e30  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_bool_TESForm {
class TESForm;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_bool_TESForm(BSScript::Variable& baseValue, void* callback, TESForm* arg1, unsigned int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, bool, TESForm*, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESForm* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    uint32_t arg2 = 1 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0u;
    return BSScript_NativeFunction2_StubHandler_CallStub_bool_TESForm(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_bool_TESForm

// @f4 0x141440f20  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_bool_TESForm {
class TESForm;
class TESObjectREFR;

namespace BGSMod {
namespace Attachment {
    class Mod;
} // namespace Attachment
} // namespace BGSMod

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSMod::Attachment::Mod* BSScript_TypeTraits_BGSMod_Attachment_Mod_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_TESForm(BSScript::Variable& baseValue, void* callback, TESForm* arg1, BGSMod::Attachment::Mod* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<TESObjectREFR, bool, TESForm*, BGSMod::Attachment::Mod*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESForm* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    BGSMod::Attachment::Mod* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_BGSMod_Attachment_Mod_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_TESObjectREFR_bool_TESForm(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_TESObjectREFR_bool_TESForm

// @f4 0x141441000  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_TESNPC {
// src: PC_PDB_2019 0x141441000
class Actor;
class TESNPC;
class BGSEncounterZone;
namespace GameScript { class RefrOrInventoryObj; }

namespace BSScript {

class IVirtualMachine;
namespace Internal { class VirtualMachine; }

class TypeInfo
{
public:
    enum RawType { kNone = 0, kObject = 1, kString = 2, kInt = 3 };
    RawType GetRawType() const;
    unsigned __int64 uiData;
};

class Variable
{
public:
    TypeInfo kType;  // +0x00
    int iValue;      // +0x08
    int pad0c;
};

class StackFrame;
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPage);
};

class StackFrame
{
public:
    Stack* pParent;          // +0x00
    char pad08[0x30];
    unsigned int uiArgCount; // +0x38
};

class NativeFunctionBase
{
public:
    virtual ~NativeFunctionBase();
    char pad08[0x48];
};

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 : public NativeFunctionBase
{
public:
    struct DummyStruct {};
    typedef R (*Function)(IVirtualMachine*, unsigned int, Base*, A1, A2, A3);
    template <class R2, class B1, class B2, class B3, int I, class D>
    struct StubHandler
    {
        static bool CallStub(Variable& arSelf, R2 (*apFunc)(IVirtualMachine*, unsigned int, Base*, B1, B2, B3), B1 aArg1, B2 aArg2, B3 aArg3,
                             Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetVal);
    };
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;
public:
    Function pFunction; // +0x50
};

}

// BSScript::TypeTraits<TESNPC*>::ExtractFromVariable / TypeTraits<BGSEncounterZone*>::ExtractFromVariable
TESNPC* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const BSScript::Variable& arVar, BSScript::Internal::VirtualMachine& arVM);
BGSEncounterZone* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(const BSScript::Variable& arVar, BSScript::Internal::VirtualMachine& arVM);

template <class T> struct LocalTypeTraits;
template <> struct LocalTypeTraits<TESNPC*>
{
    static TESNPC* ExtractFromVariable(const BSScript::Variable& arVar, BSScript::Internal::VirtualMachine& arVM) { return BSScript_TypeTraits_TESNPC_ExtractFromVariable(arVar, arVM); }
};
template <> struct LocalTypeTraits<BGSEncounterZone*>
{
    static BGSEncounterZone* ExtractFromVariable(const BSScript::Variable& arVar, BSScript::Internal::VirtualMachine& arVM) { return BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(arVar, arVM); }
};
template <> struct LocalTypeTraits<unsigned int>
{
    static unsigned int ExtractFromVariable(const BSScript::Variable& arVar, BSScript::Internal::VirtualMachine&)
    {
        if (arVar.kType.GetRawType() != BSScript::TypeInfo::kInt)
            return 0;
        int iValue = arVar.iValue;
        return iValue < 0 ? 0 : iValue;
    }
};
template <class T> inline T ExtractArg(const BSScript::StackFrame& arFrame, unsigned int auiIndex, unsigned int auiPage, BSScript::Internal::VirtualMachine& arVM)
{
    if (arFrame.uiArgCount > auiIndex)
        return LocalTypeTraits<T>::ExtractFromVariable(arFrame.pParent->GetStackFrameVariable(&arFrame, auiIndex, auiPage), arVM);
    return T();
}

namespace BSScript {

template <>
bool NativeFunction3<GameScript::RefrOrInventoryObj, Actor*, TESNPC*, unsigned int, BGSEncounterZone*>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.pParent->GetPageForFrame(&arStackFrame);
    TESNPC* pArg1 = ExtractArg<TESNPC*>(arStackFrame, 0, uiPage, arVM);
    unsigned int uiArg2 = ExtractArg<unsigned int>(arStackFrame, 1, uiPage, arVM);
    BGSEncounterZone* pArg3 = ExtractArg<BGSEncounterZone*>(arStackFrame, 2, uiPage, arVM);
    return StubHandler<Actor*, TESNPC*, unsigned int, BGSEncounterZone*, 0, DummyStruct>::CallStub(arSelf, pFunction, pArg1, uiArg2, pArg3, &arVM, auiStackID, arRetVal);
}

}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_TESNPC

// @f4 0x141441120  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_GameScript_RefrOrInventoryObj_float {
struct VMArgList;

// Value cell in the frame: the type tag, then the numeric payload at +0x08.
struct VMValue {
    uint64_t tag;
    float number;
};

// Argument frame: the argument list at +0x00 and the argument count at +0x38.
struct StackFrame {
    VMArgList* argList;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t numArgs;
};

// Binding object whose pointer field at +0x50 is passed on to the implementation.
struct NativeBinding {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* target;
};

uint32_t BSScript_Stack_GetPageForFrame(VMArgList* argList, StackFrame* state);
VMValue* BSScript_Stack_GetStackFrameVariable(VMArgList* argList, StackFrame* state, uint32_t index, uint32_t offset);
uint32_t BSScript_TypeInfo_GetRawType(VMValue* value);
bool BSScript_NativeFunction3_StubHandler_CallStub_GameScript_RefrOrInventoryObj_float(void* context, void* target, float first, float second, float third, void* extra, uint32_t mode, void* argument);

// Reads one float argument; zero when the argument is missing or not a number.
static inline float ReadFloatArgument(StackFrame* state, uint32_t index, uint32_t offset)
{
    if (state->numArgs > index) {
        VMValue* cell = BSScript_Stack_GetStackFrameVariable(state->argList, state, index, offset);
        float result;
        if (BSScript_TypeInfo_GetRawType(cell) == 4) {
            result = cell->number;
        } else {
            result = 0.0f;
        }
        return result;
    }
    return 0.0f;
}

// Forwards three optional float arguments from the frame to the bound implementation.
bool BSScript_NativeFunction3_MarshallAndDispatch_GameScript(NativeBinding* binding, void* arSelf, void* arVM, uint32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    uint32_t offset = BSScript_Stack_GetPageForFrame(arStackFrame->argList, arStackFrame);
    float first = ReadFloatArgument(arStackFrame, 0, offset);
    float second = ReadFloatArgument(arStackFrame, 1, offset);
    float third = ReadFloatArgument(arStackFrame, 2, offset);
    return BSScript_NativeFunction3_StubHandler_CallStub_GameScript_RefrOrInventoryObj_float(arSelf, binding->target, first, second, third, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_GameScript_RefrOrInventoryObj_float

// @f4 0x141441270  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_GameScript_RefrOrInventoryObj_BSFixedString {

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
const Variable* BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern void (*atexit_BSFixedString_QEmptyString_empty)();
const BSFixedString* BSScript_Variable_AsStringReference(const Variable* var);
void BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int atexit_atonexit(void (*fn)());
void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const Variable* var, void* vm);
bool BSScript_NativeFunction3_StubHandler_CallStub_GameScript_RefrOrInventoryObj_BSFixedString(Variable* self, void* callback, void* a0, const BSFixedString* a1, const BSFixedString* a2, void* vm, uint32_t stackId, Variable* outResult);
}

static inline const BSFixedString* UnpackString(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx));
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty));
    }
    return &BSFixedString_QEmptyString_empty;
}

static inline void* UnpackObj_BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const StackFrame& frame, uint32_t idx, uint32_t baseIdx, void* vm) {
    if (idx < frame.size) {
        return BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx), vm);
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x141441270
bool NativeFunction::MarshallAndDispatch(
    Variable& arSelf,
    void* arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    void* a0 = UnpackObj_BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arStackFrame, 0, baseIdx, arVM);
    const BSFixedString* a1 = UnpackString(arStackFrame, 1, baseIdx);
    const BSFixedString* a2 = UnpackString(arStackFrame, 2, baseIdx);
    return BSScript_NativeFunction3_StubHandler_CallStub_GameScript_RefrOrInventoryObj_BSFixedString(&arSelf, this->callback, a0, a1, a2, arVM, auiStackID, &arRetVal);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_GameScript_RefrOrInventoryObj_BSFixedString

// @f4 0x1414413f0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_TESObjectREFR_float {
struct VMArgList;

// Value cell in the frame: the type tag, then the numeric payload at +0x08.
struct VMValue {
    uint64_t tag;
    float number;
};

// Argument frame: the argument list at +0x00 and the argument count at +0x38.
struct StackFrame {
    VMArgList* argList;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t numArgs;
};

// Binding object whose pointer field at +0x50 is passed on to the implementation.
struct NativeBinding {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* target;
};

uint32_t BSScript_Stack_GetPageForFrame(VMArgList* argList, StackFrame* state);
VMValue* BSScript_Stack_GetStackFrameVariable(VMArgList* argList, StackFrame* state, uint32_t index, uint32_t offset);
uint32_t BSScript_TypeInfo_GetRawType(VMValue* value);
bool BSScript_NativeFunction3_StubHandler_CallStub_TESObjectREFR_float(void* context, void* target, float first, float second, float third, void* extra, uint32_t mode, void* argument);

// Reads one float argument; zero when the argument is missing or not a number.
static inline float ReadFloatArgument(StackFrame* state, uint32_t index, uint32_t offset)
{
    if (state->numArgs > index) {
        VMValue* cell = BSScript_Stack_GetStackFrameVariable(state->argList, state, index, offset);
        float result;
        if (BSScript_TypeInfo_GetRawType(cell) == 4) {
            result = cell->number;
        } else {
            result = 0.0f;
        }
        return result;
    }
    return 0.0f;
}

// Forwards three optional float arguments from the frame to the bound implementation.
bool BSScript_NativeFunction3_MarshallAndDispatch_TESObjectREFR(NativeBinding* binding, void* arSelf, void* arVM, uint32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    uint32_t offset = BSScript_Stack_GetPageForFrame(arStackFrame->argList, arStackFrame);
    float first = ReadFloatArgument(arStackFrame, 0, offset);
    float second = ReadFloatArgument(arStackFrame, 1, offset);
    float third = ReadFloatArgument(arStackFrame, 2, offset);
    return BSScript_NativeFunction3_StubHandler_CallStub_TESObjectREFR_float(arSelf, binding->target, first, second, third, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_TESObjectREFR_float

// @f4 0x141441540  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings {

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        uint32_t uintVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;

    uint32_t GetSize() const { return size; }
    void* GetParent() const { return parent; }
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t __fastcall BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
Variable* __fastcall BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
const BSFixedString* __fastcall BSScript_Variable_AsStringReference(const Variable* var);
void __fastcall BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int __fastcall atexit_atonexit(void (*fn)());
void* __fastcall BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const Variable* var, void* vm);
bool __fastcall BSScript_NativeFunction3_StubHandler_CallStub_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings(Variable* self, void* callback, const BSFixedString* a0, void* a1, const BSFixedString* a2, void* vm, uint32_t stackId, Variable* outResult);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern void (*atexit_BSFixedString_QEmptyString_empty)();
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x141441540
bool NativeFunction::MarshallAndDispatch(
    Variable& arSelf,
    void* arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(arStackFrame.GetParent(), &arStackFrame);

    const BSFixedString* a0;
    if (0 < arStackFrame.GetSize()) {
        a0 = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 0, baseIdx));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
            atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty));
        }
        a0 = &BSFixedString_QEmptyString_empty;
    }

    void* a1;
    if (1 < arStackFrame.GetSize()) {
        a1 = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 1, baseIdx), arVM);
    } else {
        a1 = 0;
    }

    const BSFixedString* a2;
    if (2 < arStackFrame.GetSize()) {
        a2 = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 2, baseIdx));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
            atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty));
        }
        a2 = &BSFixedString_QEmptyString_empty;
    }

    return BSScript_NativeFunction3_StubHandler_CallStub_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings(&arSelf, this->callback, a0, a1, a2, arVM, auiStackID, &arRetVal);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings

// @f4 0x1414416c0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_BSFixedString_float {
struct Item;
struct Object;

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
extern char atexit_BSFixedString_QEmptyString_empty;


extern Object BSFixedString_QEmptyString_empty;

struct Element {
    uint64_t unk00;
    union {
        void* pointer;
        float number;
    } unk08;
};

struct StackFrame {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t count;
};

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};
uint32_t BSScript_Stack_GetPageForFrame(void*, Container*);
Item* BSScript_Stack_GetStackFrameVariable(void*, Container*, uint32_t, uint32_t);
Object* BSScript_Variable_AsStringReference(Item*);
uint32_t BSScript_TypeInfo_GetRawType(Item*);
void BSFixedString_ctor_char(Object*, const char*);
void atexit_atonexit(void* global);
void BSScript_NativeFunction3_StubHandler_CallStub_BSFixedString_float(void* receiver, void* value, BSFixedString* name,
                   bool flag, float number, void* context, uint32_t mode, void* extra);

void BSScript_NativeFunction3_MarshallAndDispatch_BSFixedString(Source* source, void* arSelf, void* arVM,
                   uint32_t auiStackID, void* arRetVal, StackFrame* arStackFrame)
{
    int index = BSScript_Stack_GetPageForFrame(arStackFrame->unk00, reinterpret_cast<Container*>(arStackFrame));

    BSFixedString* name;
    if (arStackFrame->count > 0) {
        name = reinterpret_cast<BSFixedString*>(BSScript_Variable_AsStringReference(reinterpret_cast<Item*>(reinterpret_cast<Element*>(BSScript_Stack_GetStackFrameVariable(arStackFrame->unk00, reinterpret_cast<Container*>(arStackFrame), 0, index)))));
    } else {
        name = reinterpret_cast<BSFixedString*>(&BSFixedString_QEmptyString_empty);
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(reinterpret_cast<Object*>(name), str_empty);
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
    }

    bool flag;
    if (arStackFrame->count > 1) {
        Element* second = reinterpret_cast<Element*>(BSScript_Stack_GetStackFrameVariable(arStackFrame->unk00, reinterpret_cast<Container*>(arStackFrame), 1, index));
        if (BSScript_TypeInfo_GetRawType(reinterpret_cast<Item*>(second)) == 5) {
            flag = second->unk08.pointer != 0;
        } else {
            flag = false;
        }
    } else {
        flag = false;
    }

    float number;
    if (arStackFrame->count > 2) {
        Element* third = reinterpret_cast<Element*>(BSScript_Stack_GetStackFrameVariable(arStackFrame->unk00, reinterpret_cast<Container*>(arStackFrame), 2, index));
        number = BSScript_TypeInfo_GetRawType(reinterpret_cast<Item*>(third)) == 4 ? third->unk08.number : 0.0f;
    } else {
        number = 0.0f;
    }

    BSScript_NativeFunction3_StubHandler_CallStub_BSFixedString_float(arSelf, source->unk50, name, flag, number, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_BSFixedString_float

// @f4 0x141441820  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings_2 {

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
const Variable* BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern void (*atexit_BSFixedString_QEmptyString_empty)();
const BSFixedString* BSScript_Variable_AsStringReference(const Variable* var);
void BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int atexit_atonexit(void (*fn)());
void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const Variable* var, void* vm);
bool BSScript_NativeFunction3_StubHandler_CallStub_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings_2(Variable* self, void* callback, void* a0, const BSFixedString* a1, const BSFixedString* a2, void* vm, uint32_t stackId, Variable* outResult);
}

static inline const BSFixedString* UnpackString(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx));
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty));
    }
    return &BSFixedString_QEmptyString_empty;
}

static inline void* UnpackObj_BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const StackFrame& frame, uint32_t idx, uint32_t baseIdx, void* vm) {
    if (idx < frame.size) {
        return BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx), vm);
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x141441820
bool NativeFunction::MarshallAndDispatch(
    Variable& arSelf,
    void* arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    void* a0 = UnpackObj_BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arStackFrame, 0, baseIdx, arVM);
    const BSFixedString* a1 = UnpackString(arStackFrame, 1, baseIdx);
    const BSFixedString* a2 = UnpackString(arStackFrame, 2, baseIdx);
    return BSScript_NativeFunction3_StubHandler_CallStub_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings_2(&arSelf, this->callback, a0, a1, a2, arVM, auiStackID, &arRetVal);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_TESObjectREFR_bool_BSFixedString_BGSTESObjectREFRBindings_2

// @f4 0x1414419a0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_BGSComponent {
class BGSComponent;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
BGSComponent* BSScript_TypeTraits_BGSComponent_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction3_StubHandler_CallStub_BGSComponent(BSScript::Variable& baseValue, void* callback, BGSComponent* arg1, unsigned int arg2, bool arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 {
public:
    virtual ~NativeFunction3() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction3<TESObjectREFR, bool, BGSComponent*, unsigned int, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSComponent* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSComponent_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    uint32_t arg2 = 1 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0u;
    bool arg3 = 2 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 2, page)) : false;
    return BSScript_NativeFunction3_StubHandler_CallStub_BGSComponent(arSelf, callback, arg1, arg2, arg3, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_BGSComponent

// @f4 0x141441ad0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_BGSKeyword {
class BGSKeyword;
class BGSLocation;
class BGSMessage;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSLocation* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSMessage* BSScript_TypeTraits_BGSMessage_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction3_StubHandler_CallStub_BGSKeyword(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BGSMessage* arg2, BGSLocation* arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 {
public:
    virtual ~NativeFunction3() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction3<TESObjectREFR, bool, BGSKeyword*, BGSMessage*, BGSLocation*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSKeyword* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    BGSMessage* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_BGSMessage_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    BGSLocation* arg3 = 2 < arStackFrame.size ? BSScript_TypeTraits_BGSLocation_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 2, page), arVM) : nullptr;
    return BSScript_NativeFunction3_StubHandler_CallStub_BGSKeyword(arSelf, callback, arg1, arg2, arg3, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_BGSKeyword

// @f4 0x141441bf0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_FormOrInventoryObj {
// src: PC_PDB_2019 0x141441bf0

class TESObjectREFR;

namespace GameScript
{
class FormOrInventoryObj
{
public:
    void* pForm;
    void* pInventory;
    ~FormOrInventoryObj() {}
} __declspec(align(16));
}

namespace BSScript
{

class Variable;
class StackFrame;
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool
    };

    RawType GetRawType() const;

private:
    unsigned __int64 uiRaw;
};

class Variable
{
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

class Stack
{
public:
    unsigned int GetPageForFrame(StackFrame const* apFrame) const;
    Variable& GetStackFrameVariable(StackFrame const* apFrame, unsigned int auiIndex, unsigned int auiPage);
};

class StackFrame
{
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<GameScript::FormOrInventoryObj>
{
    static GameScript::FormOrInventoryObj GetFromStackFrame(StackFrame const& arFrame, unsigned int auiIndex,
                                                            unsigned int auiPage, IVirtualMachine& arVM);
};

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};
}

namespace NF_util
{
class NativeFunctionBase
{
public:
    virtual ~NativeFunctionBase();

private:
    unsigned char aucBase[72];
};
}

template <class T1, class T2, class T3, class T4, class T5>
class NativeFunction3 : public NF_util::NativeFunctionBase
{
public:
    typedef bool (*StubFn)(IVirtualMachine*, unsigned int, T1*, T3, T4, T5);

    struct DummyStruct
    {
    };

    template <class Ret, class A1, class A2, class A3, int N, class Dummy>
    struct StubHandler
    {
        static bool CallStub(Variable& arSelf, StubFn apStub, A1 a1, A2 a2, A3 a3,
                             Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue);
    };

    StubFn pStub;

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID,
                                     Variable& arRetVal, StackFrame const& arStackFrame) const;
};

template <class T1, class T2, class T3, class T4, class T5>
bool NativeFunction3<T1, T2, T3, T4, T5>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM,
                                                             unsigned int auiStackID, Variable& arRetVal,
                                                             StackFrame const& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);

    __declspec(align(16)) unsigned char buf[16];
    {
        GameScript::FormOrInventoryObj tmp = TypeTraits<GameScript::FormOrInventoryObj>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
        memcpy(buf, &tmp, 16);
    }
    GameScript::FormOrInventoryObj& p1 = *(GameScript::FormOrInventoryObj*)buf;
    unsigned int p2;
    if (arStackFrame.uiSize > 1)
    {
        Variable& rVar = arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 1, uiPage);
        if (rVar.VarType.GetRawType() == TypeInfo::kInt)
            p2 = ((int)rVar.uiValue < 0) ? 0 : (unsigned int)rVar.uiValue;
        else
            p2 = 0;
    }
    else
    {
        p2 = 0;
    }

    bool p3;
    if (arStackFrame.uiSize > 2)
    {
        Variable& rVar = arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 2, uiPage);
        if (rVar.VarType.GetRawType() == TypeInfo::kBool)
            p3 = rVar.uiValue != 0;
        else
            p3 = false;
    }
    else
    {
        p3 = false;
    }

    return StubHandler<T2, T3, T4, T5, 0, DummyStruct>::CallStub(arSelf, pStub, p1, p2, p3, &arVM, auiStackID,
                                                                arRetVal);
}

template class NativeFunction3<TESObjectREFR, bool, GameScript::FormOrInventoryObj, unsigned int, bool>;
}
}   // namespace ns_BSScript_NativeFunction3_MarshallAndDispatch_FormOrInventoryObj

// @f4 0x141441d10  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_TESObjectREFR_float_bool {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2, class A3, class A4>
class NativeFunction4 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, Base*, A1, A2, A3, A4);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, class P4, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, P4 a4, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x141441d10
template <>
bool NativeFunction4<TESObjectREFR, void, TESObjectREFR*, float, float, bool >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    TESObjectREFR* arg1 = TypeTraits<TESObjectREFR* >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    float arg3 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    bool arg4 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 3, page, arVM);
    return StubHandler<void, TESObjectREFR*, float, float, bool, 0, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, arg4, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_TESObjectREFR_float_bool

// @f4 0x141441e90  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_BGSKeyword {
class Actor;
class BGSKeyword;
class TESObjectREFR;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction4_StubHandler_CallStub_BGSKeyword(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, Actor* arg2, bool arg3, TESObjectREFR* arg4, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3, class A4>
class NativeFunction4 {
public:
    virtual ~NativeFunction4() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction4<TESObjectREFR, void, BGSKeyword*, Actor*, bool, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSKeyword* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    Actor* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    bool arg3 = 2 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 2, page)) : false;
    TESObjectREFR* arg4 = 3 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 3, page), arVM) : nullptr;
    return BSScript_NativeFunction4_StubHandler_CallStub_BGSKeyword(arSelf, callback, arg1, arg2, arg3, arg4, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_BGSKeyword

// @f4 0x141441fe0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_TESTopic {
class Actor;
class TESObjectREFR;
class TESTopic;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
Actor* BSScript_TypeTraits_Actor_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESObjectREFR* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESTopic* BSScript_TypeTraits_TESTopic_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction4_StubHandler_CallStub_TESTopic(BSScript::Variable& baseValue, void* callback, TESTopic* arg1, Actor* arg2, bool arg3, TESObjectREFR* arg4, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3, class A4>
class NativeFunction4 {
public:
    virtual ~NativeFunction4() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction4<TESObjectREFR, void, TESTopic*, Actor*, bool, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESTopic* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESTopic_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    Actor* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_Actor_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    bool arg3 = 2 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 2, page)) : false;
    TESObjectREFR* arg4 = 3 < arStackFrame.size ? BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 3, page), arVM) : nullptr;
    return BSScript_NativeFunction4_StubHandler_CallStub_TESTopic(arSelf, callback, arg1, arg2, arg3, arg4, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_TESTopic

// @f4 0x141442130  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_TESObjectREFR_bool_float {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2, class A3, class A4>
class NativeFunction4 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, Base*, A1, A2, A3, A4);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, class P4, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, P4 a4, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x141442130
template <>
bool NativeFunction4<TESObjectREFR, bool, float, float, float, float >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    float arg1 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    float arg3 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    float arg4 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 3, page, arVM);
    return StubHandler<bool, float, float, float, float, 0, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, arg4, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_TESObjectREFR_bool_float

// @f4 0x1414422d0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_TESObjectREFR_TESForm {
struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        uint32_t uintVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;

    uint32_t GetSize() const { return size; }
    void* GetParent() const { return parent; }
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t __fastcall BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
Variable* __fastcall BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
void* __fastcall BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(const Variable* var, void* vm);
void* __fastcall BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const Variable* var, void* vm);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const Variable* var);
bool __fastcall BSScript_NativeFunction4_StubHandler_CallStub_TESObjectREFR_TESForm(Variable* self, void* callback, void* a0, uint32_t a1, bool a2, void* a3, void* vm, uint32_t stackId, Variable* outResult);
}

static inline uint32_t UnpackUInt(const Variable* var) {
    if (BSScript_TypeInfo_GetRawType(var) == 3) {
        int32_t v = var->intVal;
        return v < 0 ? 0u : static_cast<uint32_t>(v);
    }
    return 0;
}

static inline bool UnpackBool(const Variable* var) {
    if (BSScript_TypeInfo_GetRawType(var) == 5) {
        return var->raw != 0;
    }
    return false;
}

// Marshals 4 script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1414422d0
bool NativeFunction::MarshallAndDispatch(
    Variable& arSelf,
    void* arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(arStackFrame.GetParent(), &arStackFrame);

    void* a0;
    if (0 < arStackFrame.GetSize()) {
        a0 = BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 0, baseIdx), arVM);
    } else {
        a0 = 0;
    }

    uint32_t a1;
    if (1 < arStackFrame.GetSize()) {
        a1 = UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 1, baseIdx));
    } else {
        a1 = 0;
    }

    bool a2;
    if (2 < arStackFrame.GetSize()) {
        a2 = UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 2, baseIdx));
    } else {
        a2 = false;
    }

    void* a3;
    if (3 < arStackFrame.GetSize()) {
        a3 = BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 3, baseIdx), arVM);
    } else {
        a3 = 0;
    }

    return BSScript_NativeFunction4_StubHandler_CallStub_TESObjectREFR_TESForm(&arSelf, this->callback, a0, a1, a2, a3, arVM, auiStackID, &arRetVal);
}
}   // namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_TESObjectREFR_TESForm

// @f4 0x141442430  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_GameScript {
namespace GameScript {
class FormOrInventoryObj {
public:
    FormOrInventoryObj() {}
    explicit FormOrInventoryObj(uint64_t auiHandle);

    TESForm* pFormOrContainer;
    unsigned short usUniqueID;
};
}

namespace BSStringPool { class Entry; }
template<class T, class U> struct BSTTuple;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer { T* pPtr; };

namespace BSScript {
class IComplexType;
class ObjectTypeInfo;
class TypeInfo {
public:
    enum RawType { Integer = 3, Boolean = 5 };
    RawType GetRawType() const;
private:
    union { RawType rawType; IComplexType* complexType; };
};
class Variable {
public:
    TypeInfo VarType;
    uint64_t uiValue;
};

class IFunction {
public:
    virtual ~IFunction();
private:
    unsigned int uiRefCount;
};

class StackFrame;
class Stack {
public:
    unsigned int GetPageForFrame(const StackFrame*) const;
    Variable& GetStackFrameVariable(const StackFrame*, unsigned int, unsigned int);
};
class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    BSTSmartPointer<IFunction> pOwningFunction;
    BSTSmartPointer<ObjectTypeInfo> pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
};

class IVirtualMachine {};
namespace Internal {
class VirtualMachine : public IVirtualMachine {};
class VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* entries;
    unsigned short parameterCount;
    unsigned short totalCount;
};
}
namespace NF_util {
// Member names inferred from construction and the function metadata accessors.
class NativeFunctionBase : public IFunction {
    BSFixedString functionName;
    BSFixedString objectName;
    BSFixedString stateName;
    TypeInfo returnType;
    Internal::VDescTable variables;
    bool isStatic;
    bool uiUnknown41; // meaning unknown
    bool uiUnknown42; // meaning unknown
    unsigned int userFlags;
    BSFixedString docString;
};
}

template<class T> class TypeTraits {
public:
    static T ExtractFromVariable(const Variable&, IVirtualMachine&);
    static T GetFromStackFrame(const StackFrame& frame, unsigned int index, unsigned int page, IVirtualMachine& vm)
    {
        return index < frame.uiSize
            ? ExtractFromVariable(frame.rkParent.GetStackFrameVariable(&frame, index, page), vm) : T();
    }
};

template<> inline int TypeTraits<int>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
{
    int iResult;
    if (arVar.VarType.GetRawType() == TypeInfo::Integer)
        iResult = static_cast<int>(arVar.uiValue);
    else
        iResult = 0;
    return iResult;
}
template<> inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
{
    bool bResult;
    if (arVar.VarType.GetRawType() == TypeInfo::Boolean)
        bResult = arVar.uiValue != 0;
    else
        bResult = false;
    return bResult;
}
template<> class TypeTraits<GameScript::FormOrInventoryObj> {
public:
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame&, unsigned int, unsigned int,
                                                            IVirtualMachine&);
};

template<class Self, class R, class A, class B, class C, class D>
class NativeFunction4 : public NF_util::NativeFunctionBase {
protected:
    virtual bool MarshallAndDispatch(Variable&, Internal::VirtualMachine&, unsigned int,
                                     Variable&, const StackFrame&) const;
private:
    typedef R (*Callback)(IVirtualMachine*, unsigned int, Self*, A, B, C, D);
    Callback callback; // Name inferred from its use by CallStub.
    struct DummyStruct;
    template<class Result, class A1, class A2, class A3, class A4, int Kind, class Tag>
    struct StubHandler {
        static bool CallStub(Variable&, Callback, A1, A2, A3, A4,
                             Internal::VirtualMachine*, unsigned int, Variable&);
    };
};

// src: PC_PDB_2019 0x141442430
template<> bool NativeFunction4<TESObjectREFR, bool, GameScript::FormOrInventoryObj, int, bool,
                                TESObjectREFR*>::MarshallAndDispatch(
    Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID,
    Variable& arRetVal, const StackFrame& arStackFrame) const
{
    const unsigned int page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    GameScript::FormOrInventoryObj p1;
    {
        GameScript::FormOrInventoryObj kTmp = TypeTraits<GameScript::FormOrInventoryObj>::GetFromStackFrame(arStackFrame, 0, page, arVM);
        p1 = kTmp;
    }
    int p2 = TypeTraits<int>::GetFromStackFrame(arStackFrame, 1, page, arVM);
    bool p3 = TypeTraits<bool>::GetFromStackFrame(arStackFrame, 2, page, arVM);
    TESObjectREFR* p4 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 3, page, arVM);

    typedef StubHandler<bool, GameScript::FormOrInventoryObj, int, bool, TESObjectREFR*,
                        0, DummyStruct> Handler;
    return Handler::CallStub(arSelf, callback, p1, p2, p3, p4, &arVM, auiStackID, arRetVal);
}
}
}   // namespace ns_BSScript_NativeFunction4_MarshallAndDispatch_GameScript

// @f4 0x141442590  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_GameScript_RefrOrInventoryObj_TESForm {
class TESForm;
class TESObjectREFR;

namespace GameScript {
    class RefrOrInventoryObj;
} // namespace GameScript

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
TESForm* BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction5_StubHandler_CallStub_GameScript(BSScript::Variable& baseValue, void* callback, TESForm* arg1, unsigned int arg2, bool arg3, bool arg4, bool arg5, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 5 ? (v->value.raw != 0) : false;
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
class NativeFunction5 {
public:
    virtual ~NativeFunction5() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction5<GameScript::RefrOrInventoryObj, TESObjectREFR*, TESForm*, unsigned int, bool, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    TESForm* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    uint32_t arg2 = 1 < arStackFrame.size ? UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page)) : 0u;
    bool arg3 = 2 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 2, page)) : false;
    bool arg4 = 3 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 3, page)) : false;
    bool arg5 = 4 < arStackFrame.size ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 4, page)) : false;
    return BSScript_NativeFunction5_StubHandler_CallStub_GameScript(arSelf, callback, arg1, arg2, arg3, arg4, arg5, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_GameScript_RefrOrInventoryObj_TESForm

// @f4 0x141442730  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_GameScript_RefrOrInventoryObj_bool {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    FormOrInventoryObj();

    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

class Variable;

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    ~Variable() { Cleanup(); }
    Variable& operator=(Variable&& a_rhs) {
        TypeInfo tmpType = varType;
        varType = a_rhs.varType;
        a_rhs.varType = tmpType;
        uint64_t tmpVal = value.raw;
        value.raw = a_rhs.value.raw;
        a_rhs.value.raw = tmpVal;
        return *this;
    }

    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;

private:
    void Cleanup();
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<GameScript::RefrOrInventoryObj> {
    static GameScript::RefrOrInventoryObj ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static GameScript::RefrOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        return (auiArg < arFrame.uiSize)
            ? ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM)
            : GameScript::RefrOrInventoryObj();
    }
};

}  // namespace BSScript


namespace BSScript {

template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
class NativeFunction5 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, Base*, A1, A2, A3, A4, A5);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, class P4, class P5, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, P4 a4, P5 a5, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
        static __forceinline bool Dispatch(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, P4 a4, P5 a5, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue) {
            return CallStub(arSelf, apStub, a1, a2, a3, a4, a5, &arVM, auiStackID, arResultValue);
        }
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x141442730
template <>
bool NativeFunction5<GameScript::RefrOrInventoryObj, bool, GameScript::RefrOrInventoryObj, float, float, float, bool >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    GameScript::RefrOrInventoryObj p1 = TypeTraits<GameScript::RefrOrInventoryObj >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    float arg3 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    float arg4 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 3, page, arVM);
    bool arg5 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 4, page, arVM);
    return StubHandler<bool, GameScript::RefrOrInventoryObj, float, float, float, bool, 0, DummyStruct >::CallStub(arSelf, pStub, p1, arg2, arg3, arg4, arg5, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_GameScript_RefrOrInventoryObj_bool

// @f4 0x141442940  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_BGSSoundOutput {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
class NativeFunction5 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, Base*, A1, A2, A3, A4, A5);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, class P4, class P5, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, P4 a4, P5 a5, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x141442940
template <>
bool NativeFunction5<TESObjectREFR, void, float, float, BGSSoundOutput*, bool, bool >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    float arg1 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    BGSSoundOutput* arg3 = TypeTraits<BGSSoundOutput* >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    bool arg4 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 3, page, arVM);
    bool arg5 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 4, page, arVM);
    return StubHandler<void, float, float, BGSSoundOutput*, bool, bool, 0, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, arg4, arg5, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_BGSSoundOutput

// @f4 0x141442cf0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_bool_BSFixedString {

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
const Variable* BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern void (*atexit_BSFixedString_QEmptyString_empty)();
const BSFixedString* BSScript_Variable_AsStringReference(const Variable* var);
void BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int atexit_atonexit(void (*fn)());
void* BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const Variable* var, void* vm);
bool BSScript_NativeFunction5_StubHandler_CallStub_bool_BSFixedString(Variable* self, void* callback, const BSFixedString* a0, const BSFixedString* a1, void* a2, const BSFixedString* a3, const BSFixedString* a4, void* vm, uint32_t stackId, Variable* outResult);
}

static inline const BSFixedString* UnpackString(const StackFrame& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx));
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty));
    }
    return &BSFixedString_QEmptyString_empty;
}

static inline void* UnpackObj_BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(const StackFrame& frame, uint32_t idx, uint32_t baseIdx, void* vm) {
    if (idx < frame.size) {
        return BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, idx, baseIdx), vm);
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x141442cf0
bool NativeFunction::MarshallAndDispatch(
    Variable& arSelf,
    void* arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    const BSFixedString* a0 = UnpackString(arStackFrame, 0, baseIdx);
    const BSFixedString* a1 = UnpackString(arStackFrame, 1, baseIdx);
    void* a2 = UnpackObj_BSScript_TypeTraits_TESObjectREFR_ExtractFromVariable(arStackFrame, 2, baseIdx, arVM);
    const BSFixedString* a3 = UnpackString(arStackFrame, 3, baseIdx);
    const BSFixedString* a4 = UnpackString(arStackFrame, 4, baseIdx);
    return BSScript_NativeFunction5_StubHandler_CallStub_bool_BSFixedString(&arSelf, this->callback, a0, a1, a2, a3, a4, arVM, auiStackID, &arRetVal);
}
}   // namespace ns_BSScript_NativeFunction5_MarshallAndDispatch_bool_BSFixedString

// @f4 0x1414433b0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction7_MarshallAndDispatch {

struct Variable {
    uint64_t type;
    union {
        int32_t intVal;
        uint32_t uintVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;

    uint32_t GetSize() const { return size; }
    void* GetParent() const { return parent; }
};

struct NativeFunction {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable& self,
        void* vm,
        uint32_t stackId,
        Variable& outResult,
        const StackFrame& frame) const;
};

extern "C" {
uint32_t __fastcall BSScript_Stack_GetPageForFrame(void* parent, const StackFrame* frame);
Variable* __fastcall BSScript_Stack_GetStackFrameVariable(void* parent, const StackFrame* frame, uint32_t idx, uint32_t baseIdx);
const BSFixedString* __fastcall BSScript_Variable_AsStringReference(const Variable* var);
void __fastcall BSFixedString_ctor_char(BSFixedString* dst, const char* src);
int __fastcall atexit_atonexit(void (*fn)());
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const Variable* var);
void* __fastcall BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(const Variable* var, void* vm);
bool __fastcall BSScript_NativeFunction7_StubHandler_CallStub(Variable* self, void* callback, const BSFixedString* a0, void* a1, uint32_t a2, bool a3, bool a4, bool a5, bool a6, void* vm, uint32_t stackId, Variable* outResult);
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty;
extern void (*atexit_BSFixedString_QEmptyString_empty_address)();
}

static inline uint32_t UnpackUInt(const Variable* var) {
    if (BSScript_TypeInfo_GetRawType(var) == 3) {
        int32_t v = var->intVal;
        return (v < 0) ? 0 : static_cast<uint32_t>(v);
    }
    return 0;
}

static inline bool UnpackBool(const Variable* var) {
    if (BSScript_TypeInfo_GetRawType(var) == 5) {
        return var->raw != 0;
    }
    return false;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1414433b0
bool NativeFunction::MarshallAndDispatch(
    Variable& arSelf,
    void* arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    uint32_t baseIdx = BSScript_Stack_GetPageForFrame(arStackFrame.GetParent(), &arStackFrame);

    const BSFixedString* a0;
    if (0 < arStackFrame.GetSize()) {
        a0 = BSScript_Variable_AsStringReference(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 0, baseIdx));
    } else {
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
            atexit_atonexit(reinterpret_cast<void (*)()>(&atexit_BSFixedString_QEmptyString_empty_address));
        }
        a0 = &BSFixedString_QEmptyString_empty;
    }

    void* a1;
    if (1 < arStackFrame.GetSize()) {
        a1 = BSScript_TypeTraits_TESForm_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 1, baseIdx), arVM);
    } else {
        a1 = 0;
    }

    uint32_t a2;
    if (2 < arStackFrame.GetSize()) {
        a2 = UnpackUInt(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 2, baseIdx));
    } else {
        a2 = 0;
    }

    bool a3;
    if (3 < arStackFrame.GetSize()) {
        a3 = UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 3, baseIdx));
    } else {
        a3 = false;
    }

    bool a4;
    if (4 < arStackFrame.GetSize()) {
        a4 = UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 4, baseIdx));
    } else {
        a4 = false;
    }

    bool a5;
    if (5 < arStackFrame.GetSize()) {
        a5 = UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 5, baseIdx));
    } else {
        a5 = false;
    }

    bool a6;
    if (6 < arStackFrame.GetSize()) {
        a6 = UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.GetParent(), &arStackFrame, 6, baseIdx));
    } else {
        a6 = false;
    }

    return BSScript_NativeFunction7_StubHandler_CallStub(&arSelf, this->callback, a0, a1, a2, a3, a4, a5, a6, arVM, auiStackID, &arRetVal);
}
}   // namespace ns_BSScript_NativeFunction7_MarshallAndDispatch

// @f4 0x141443600  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction8_MarshallAndDispatch_BGSTESObjectREFRBindings {
class TESObjectREFR;
namespace BSScript {
struct Variable {
  unsigned __int64 type;
  union {
    unsigned __int64 raw;
    float number;
    int integer;
  } value;
};
struct IVirtualMachine;
struct Stack;
struct StackFrame {
  Stack *parent;
  char invocationState[0x30];
  unsigned size;
};
} // namespace BSScript
using BSScript::IVirtualMachine;
using BSScript::Stack;
using BSScript::StackFrame;
using BSScript::Variable;
extern unsigned BSScript_Stack_GetPageForFrame(Stack *, const StackFrame *);
extern Variable *BSScript_Stack_GetStackFrameVariable(Stack *, const StackFrame *, unsigned, unsigned);
extern unsigned BSScript_TypeInfo_GetRawType(const Variable *);
namespace BSScript {
template <class Base, class Result, class A0, class A1, class A2, class A3,
          class A4, class A5, class A6, class A7>
struct NativeFunction8 {
  typedef Result (*Callback)(IVirtualMachine *, unsigned, Base *, A0, A1, A2,
                             A3, A4, A5, A6, A7);
  char functionState[0x50];
  Callback callback;
  bool MarshallAndDispatch(Variable &, IVirtualMachine &, unsigned, Variable &,
                           const StackFrame &) const;
};
}
typedef BSScript::NativeFunction8<TESObjectREFR, void, float, float, float, float,
                                  float, float, float, float> DispatchFunction;
extern bool BSScript_NativeFunction8_StubHandler_CallStub(Variable &, DispatchFunction::Callback, float, float,
                          float, float, float, float, float, float,
                          IVirtualMachine &, unsigned, Variable &);
static inline float readFloat(const Variable *argument) {
  float value;
  if (BSScript_TypeInfo_GetRawType(argument) == 4)
    value = argument->value.number;
  else
    value = 0.0f;
  return value;
}
static inline float unpack(const StackFrame &frame, unsigned index,
                           unsigned page) {
  return index < frame.size
             ? readFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page))
             : 0.0f;
}
// src: RTTI, native dispatch slot 22 of the TESObjectREFR specialization.
template <>
bool DispatchFunction::MarshallAndDispatch(Variable &arSelf, IVirtualMachine &arVM,
                                           unsigned auiStackID, Variable &arRetVal,
                                           const StackFrame &arStackFrame) const {
  unsigned page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
  float first = unpack(arStackFrame, 0, page);
  float second = unpack(arStackFrame, 1, page);
  float third = unpack(arStackFrame, 2, page);
  float fourth = unpack(arStackFrame, 3, page);
  float fifth = unpack(arStackFrame, 4, page);
  float sixth = unpack(arStackFrame, 5, page);
  float seventh = unpack(arStackFrame, 6, page);
  float eighth = unpack(arStackFrame, 7, page);
  return BSScript_NativeFunction8_StubHandler_CallStub(arSelf, callback, first, second, third, fourth, fifth, sixth,
                       seventh, eighth, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction8_MarshallAndDispatch_BGSTESObjectREFRBindings

// @f4 0x1414438c0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction8_MarshallAndDispatch_bool {
// Builds on an earlier contributor's saved attempt (best_2, 2026-12-02); change: result-variable if/else in TypeTraits<float>/<bool>::ExtractFromVariable.


// src: PC_PDB_2019
class BSFixedString
{
public:
    explicit BSFixedString(const char* text) throw(); // Q14: Empty-string construction has no unwind cleanup.

private:
    const void* entry; // src: reasoned name, pooled string entry
};

// src: reasoned names, shared empty string and its initialization state
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern void atexit_BSFixedString_QEmptyString_empty();

namespace BSScript
{
    // src: PC_PDB_2019
    class TypeInfo
    {
    public:
        enum RawType
        {
            kFloat = 4,
            kBool = 5
        };

        RawType GetRawType() const;

    private:
        uint64_t type;
    };

    class Variable
    {
    public:
        const BSFixedString& AsStringReference() const;

        TypeInfo VarType;
        union
        {
            uint64_t uiValue;
            float floatValue; // src: reasoned name, floating-point payload
        };
    };

    class IFunction;
    class ObjectTypeInfo;
    class StackFrame;

    class Stack
    {
    public:
        unsigned int GetPageForFrame(const StackFrame* frame) const;
        Variable& GetStackFrameVariable(const StackFrame* frame, unsigned int index,
                                        unsigned int page);
    };

    class StackFrame
    {
    public:
        Stack& rkParent;
        StackFrame* pPreviousFrame;
        IFunction* pOwningFunction;
        ObjectTypeInfo* pOwningObjectType;
        unsigned int uiIP;
        Variable kSelf;
        unsigned int uiSize;
        bool bInstructionsValid;
    };

    class IVirtualMachine {};

    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine {};
    }

    template <class T>
    struct TypeTraits;

    template <>
    struct TypeTraits<BGSImpactDataSet*>
    {
        static BGSImpactDataSet* ExtractFromVariable(const Variable& variable, IVirtualMachine& vm);
    };

    template <>
    struct TypeTraits<const BSFixedString&>
    {
        static const BSFixedString& ExtractFromVariable(const Variable& variable, IVirtualMachine&)
        {
            return variable.AsStringReference();
        }
    };

    template <>
    struct TypeTraits<float>
    {
        static float ExtractFromVariable(const Variable& variable, IVirtualMachine&)
        {
            float fResult;
            if (variable.VarType.GetRawType() == TypeInfo::kFloat)
                fResult = variable.floatValue;
            else
                fResult = 0.0f;
            return fResult;
        }
    };

    template <>
    struct TypeTraits<bool>
    {
        static bool ExtractFromVariable(const Variable& variable, IVirtualMachine&)
        {
            bool bResult;
            if (variable.VarType.GetRawType() == TypeInfo::kBool)
                bResult = variable.uiValue != 0;
            else
                bResult = false;
            return bResult;
        }
    };

    // src: reasoned names, native function metadata and parameter descriptors
    struct NativeParameterTable
    {
        const void* entries;
        unsigned short parameterCount;
        unsigned short totalCount;
    };

    template <class Self, class Result, class Arg0, class Arg1, class Arg2, class Arg3,
              class Arg4, class Arg5, class Arg6, class Arg7>
    class NativeFunction8
    {
        typedef Result (*Callback)(IVirtualMachine*, unsigned int, Self*, Arg0, Arg1, Arg2,
                                   Arg3, Arg4, Arg5, Arg6, Arg7);

        struct DummyStruct {};

        template <class R, class A0, class A1, class A2, class A3, class A4, class A5,
                  class A6, class A7, int Latent, class Tag>
        struct StubHandler
        {
            static bool CallStub(Variable& self, Callback callback, A0 arg0, A1 arg1, A2 arg2,
                                 A3 arg3, A4 arg4, A5 arg5, A6 arg6, A7 arg7,
                                 Internal::VirtualMachine* vm, unsigned int stackID, Variable& result);
        };

    protected:
        virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM,
                                         unsigned int auiStackID, Variable& arRetVal,
                                         const StackFrame& arStackFrame) const;

    private:
        unsigned int refCount;
        BSFixedString name;
        BSFixedString objectName;
        BSFixedString stateName;
        TypeInfo returnType;
        NativeParameterTable parameters;
        bool isStatic;
        bool isCallableFromTasklets;
        bool isLatent;
        unsigned int userFlags;
        BSFixedString documentation;
        Callback callback;
    };

    // src: PC_PDB_2019 0x1414438c0
    template <>
    bool NativeFunction8<TESObjectREFR, bool, BGSImpactDataSet*, const BSFixedString&, float,
                         float, float, float, bool, bool>::MarshallAndDispatch(
        Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID,
        Variable& arRetVal, const StackFrame& arStackFrame) const
    {
        unsigned int page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);

        BGSImpactDataSet* impactData = arStackFrame.uiSize > 0
            ? TypeTraits<BGSImpactDataSet*>::ExtractFromVariable(
                  arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, page), arVM)
            : 0;
        const BSFixedString* nodeName;
        if (arStackFrame.uiSize > 1)
        {
            nodeName = &TypeTraits<const BSFixedString&>::ExtractFromVariable(
                arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 1, page), arVM);
        }
        else
        {
            // Q14: Spell out the one-time construction of the shared empty string.
            unsigned int initializationState = BSFixedString_QEmptyString_local_static_guard;
            BSFixedString* empty = &BSFixedString_QEmptyString_empty;
            if ((initializationState & 1u) == 0)
            {
                BSFixedString_QEmptyString_local_static_guard = initializationState | 1u;
                new (empty) BSFixedString("");
                atexit(atexit_BSFixedString_QEmptyString_empty);
            }
            nodeName = empty;
        }
        float pickDirectionX = arStackFrame.uiSize > 2
            ? TypeTraits<float>::ExtractFromVariable(
                  arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 2, page), arVM)
            : 0.0f;
        float pickDirectionY = arStackFrame.uiSize > 3
            ? TypeTraits<float>::ExtractFromVariable(
                  arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 3, page), arVM)
            : 0.0f;
        float pickDirectionZ = arStackFrame.uiSize > 4
            ? TypeTraits<float>::ExtractFromVariable(
                  arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 4, page), arVM)
            : 0.0f;
        float pickLength = arStackFrame.uiSize > 5
            ? TypeTraits<float>::ExtractFromVariable(
                  arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 5, page), arVM)
            : 0.0f;
        bool applyNodeRotation = arStackFrame.uiSize > 6
            ? TypeTraits<bool>::ExtractFromVariable(
                  arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 6, page), arVM)
            : false;
        bool useNodeLocalRotation = arStackFrame.uiSize > 7
            ? TypeTraits<bool>::ExtractFromVariable(
                  arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 7, page), arVM)
            : false;

        return StubHandler<bool, BGSImpactDataSet*, const BSFixedString&, float, float, float,
                           float, bool, bool, 0, DummyStruct>::CallStub(
            arSelf, callback, impactData, *nodeName, pickDirectionX, pickDirectionY, pickDirectionZ,
            pickLength, applyNodeRotation, useNodeLocalRotation, &arVM, auiStackID, arRetVal);
    }
}
}   // namespace ns_BSScript_NativeFunction8_MarshallAndDispatch_bool

// @f4 0x141443b70  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction9_MarshallAndDispatch_TESObjectREFR {
class TESObjectREFR;
namespace BSScript {
struct Variable {
  unsigned __int64 type;
  union {
    unsigned __int64 raw;
    float number;
  } value;
};
struct IVirtualMachine;
struct Stack;
struct StackFrame {
  Stack *parent;
  char invocationState[0x30];
  unsigned size;
};
} // namespace BSScript
using BSScript::IVirtualMachine;
using BSScript::Stack;
using BSScript::StackFrame;
using BSScript::Variable;
extern unsigned BSScript_Stack_GetPageForFrame(Stack *, const StackFrame *);
extern Variable *BSScript_Stack_GetStackFrameVariable(Stack *, const StackFrame *, unsigned, unsigned);
extern unsigned BSScript_TypeInfo_GetRawType(const Variable *);
namespace BSScript {
template <class Base, class Result, class A0, class A1, class A2, class A3,
          class A4, class A5, class A6, class A7, class A8>
struct NativeFunction9 {
  typedef Result (*Callback)(IVirtualMachine *, unsigned, Base *, A0, A1, A2,
                             A3, A4, A5, A6, A7, A8);
  char functionState[0x50];
  Callback callback;
  bool MarshallAndDispatch(Variable &, IVirtualMachine &, unsigned, Variable &,
                           const StackFrame &) const;
};
} // namespace BSScript
typedef BSScript::NativeFunction9<TESObjectREFR, void, float, float, float,
                                  float, float, float, float, float, float>
    DispatchFunction;
extern bool BSScript_NativeFunction9_StubHandler_CallStub_TESObjectREFR(Variable &, DispatchFunction::Callback, float, float,
                          float, float, float, float, float, float, float,
                          IVirtualMachine &, unsigned, Variable &);

static inline float readFloat(const Variable *argument) {
  float value;
  if (BSScript_TypeInfo_GetRawType(argument) == 4)
    value = argument->value.number;
  else
    value = 0.0f;
  return value;
}
static inline float unpack(const StackFrame &frame, unsigned index,
                           unsigned page) {
  return index < frame.size
             ? readFloat(BSScript_Stack_GetStackFrameVariable(frame.parent, &frame, index, page))
             : 0.0f;
}
// src: RTTI, native dispatch slot 22 of the TESObjectREFR specialization.
template <>
bool DispatchFunction::MarshallAndDispatch(Variable &arSelf, IVirtualMachine &arVM,
                                           unsigned auiStackID, Variable &arRetVal,
                                           const StackFrame &arStackFrame) const {
  unsigned page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
  float first = unpack(arStackFrame, 0, page);
  float second = unpack(arStackFrame, 1, page);
  float third = unpack(arStackFrame, 2, page);
  float fourth = unpack(arStackFrame, 3, page);
  float fifth = unpack(arStackFrame, 4, page);
  float sixth = unpack(arStackFrame, 5, page);
  float seventh = unpack(arStackFrame, 6, page);
  float eighth = unpack(arStackFrame, 7, page);
  float ninth = unpack(arStackFrame, 8, page);
  return BSScript_NativeFunction9_StubHandler_CallStub_TESObjectREFR(arSelf, callback, first, second, third, fourth, fifth,
                       sixth, seventh, eighth, ninth, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction9_MarshallAndDispatch_TESObjectREFR

// @f4 0x141443e70  bscore/BSTArray.inl:1478
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}

void BSTArray_TESForm_BSScrapArrayAllocator_MoveItems(BSTArrayBase* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* param_rax = self;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);

    uint32_t stack_28 = 8;
    uint32_t stack_20 = aiCount;
    uint32_t arg_r8 = aiSrcIndex;
    uint32_t arg_rdx = aiDestIndex;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)self + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}

// @f4 0x141443ea0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_MoveItems {
struct GameScript_Anonymous_namespace_FadeStatus;  // GameScript::`anonymous_namespace'::FadeStatus

// BSTArray<GameScript::`anonymous_namespace'::FadeStatus, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_FadeStatusArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void GameScript_Anonymous_namespace_FadeStatusArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(GameScript::`anonymous_namespace'::FadeStatus) */);
}
}   // namespace ns_BSTArray_GameScript_FadeStatus_BSTArrayHeapAllocator_MoveItems

// @f4 0x141443f70  bsscript/bsscriptarraywrapper.h:63
namespace ns_BSScript_ArrayWrapper_BGSLocationRefType_QTypeInfo {
class BGSLocationRefType;

struct BSTSmartPointerIntrusiveRefCount {
};

// Counted pointer (no destructor here; released by hand).
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}

    void Release()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            object->DeleteThis(1);
    }

    T* pObject;
};

namespace BSScript {

class ObjectTypeInfo {
public:
    virtual void* DeleteThis(uint32_t flags);

    volatile long uiRefCount;   // 0x08
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& arTypeInfo);   // 0x48
};

class TypeInfo {
public:
    enum RawType {
        kObject = 1,
        kFirstArray = 11,
        kLastArray = 17,
        kFirstComplex = 18
    };

    TypeInfo(RawType type) { uData.raw = 0; uData.type = type; }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& arType, bool abArray);

    bool IsSimpleArray() const { return uData.type >= kFirstArray && uData.type <= kLastArray; }
    bool IsComplex() const { return uData.type >= kFirstComplex; }

    // Turns the type into an array of itself.
    void SetArray()
    {
        if (!IsSimpleArray()) {
            if (IsComplex()) {
                if (!(uData.raw & 1))
                    uData.raw |= 1;
            } else {
                uData.type = IsSimpleArray() ? uData.type : uData.type + 10;
            }
        }
    }

    union {
        uint64_t raw;
        uint32_t type;
    } uData;
};

template <class T>
class ArrayWrapper {
public:
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

}  // namespace BSScript

// src: PC_PDB_2019 0x141443f70
// The script type of an array of BGSLocationRefType objects.
template <>
BSScript::TypeInfo BSScript::ArrayWrapper<BGSLocationRefType*>::QTypeInfo(BSScript::IVirtualMachine& arVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    TypeInfo elementType = arVM.GetScriptObjectType(5, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
    spTypeInfo.Release();
    TypeInfo result = elementType;
    result.SetArray();
    return result;
}
}   // namespace ns_BSScript_ArrayWrapper_BGSLocationRefType_QTypeInfo

// @f4 0x1414440f0  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSEncounterZone_QTypeInfo_BGSTESObjectREFRBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSEncounterZone_QTypeInfo_BGSTESObjectREFRBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 106, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSEncounterZone_QTypeInfo_BGSTESObjectREFRBindings

// @f4 0x141444170  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSImpactDataSet_QTypeInfo {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSImpactDataSet_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 104, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSImpactDataSet_QTypeInfo

// @f4 0x1414441f0  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSMessage_QTypeInfo_BGSTESObjectREFRBindings {
union ScriptType
{
    uint32_t kind;
    uint64_t encoded;
};

struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();
    long uiRefCount;
};

struct TypeRegistry;
struct TypeRegistryDispatch
{
    void* reserved[9];
    bool (*findType)(TypeRegistry* registry, uint32_t formType, ObjectTypeInfo** result);
};

struct TypeRegistry
{
    TypeRegistryDispatch* dispatch;
};

ScriptType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(ScriptType* result, ObjectTypeInfo* const* info, bool isArray);

ScriptType* BSScript_TypeTraits_BGSMessage_QTypeInfo_BGSTESObjectREFRBindings(ScriptType* result, TypeRegistry* registry)
{
    ObjectTypeInfo* info = 0;
    ScriptType resolvedType;
    ScriptType fallbackType;
    const ScriptType* selection;
    if (registry->dispatch->findType(registry, 0x6c, &info))
    {
        selection = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&resolvedType, &info, false);
    }
    else
    {
        fallbackType.encoded = 0;
        selection = &fallbackType;
        fallbackType.kind = 1;
    }
    *result = *selection;

    ObjectTypeInfo* retainedInfo = info;
    if (retainedInfo && !_InterlockedDecrement(&retainedInfo->uiRefCount))
        delete retainedInfo;
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSMessage_QTypeInfo_BGSTESObjectREFRBindings

// @f4 0x141444270  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSScene_QTypeInfo_BGSTESObjectREFRBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSScene_QTypeInfo_BGSTESObjectREFRBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 126, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSScene_QTypeInfo_BGSTESObjectREFRBindings

// @f4 0x1414442f0  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSSoundOutput_QTypeInfo {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSSoundOutput_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 135, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSSoundOutput_QTypeInfo

// @f4 0x141444370  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSMod_Attachment_Mod_QTypeInfo_BGSTESObjectREFRBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSMod_Attachment_Mod_QTypeInfo_BGSTESObjectREFRBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 144, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSMod_Attachment_Mod_QTypeInfo_BGSTESObjectREFRBindings

// @f4 0x1414443f0  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESKey_QTypeInfo_BGSTESObjectREFRBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESKey_QTypeInfo_BGSTESObjectREFRBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 47, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESKey_QTypeInfo_BGSTESObjectREFRBindings

// @f4 0x141444470  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESObjectCELL_QTypeInfo_BGSTESObjectREFRBindings {
class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    volatile long refCount;     // 0x08
};

struct Value
{
    union
    {
        uint64_t raw;
        uint32_t type;
    };

    explicit Value(uint32_t valueType) : raw(0) { type = valueType; }
    Value(const Value& other) : raw(other.raw) {}
};

class IVirtualMachine
{
public:
    virtual void Unknown00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unknown40();
    virtual bool GetObject(uint32_t id, ObjectTypeInfo** object);   // 0x48
};

Value BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(ObjectTypeInfo** object, uint32_t flags);

// Fetches object 0x3F from the source as a value (type 1 when it has none).
Value BSScript_TypeTraits_TESObjectCELL_QTypeInfo_BGSTESObjectREFRBindings(IVirtualMachine* arVM)
{
    ObjectTypeInfo* pobjType = 0;
    Value result = arVM->GetObject(0x3f, &pobjType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&pobjType, 0) : Value(1);
    ObjectTypeInfo* held = pobjType;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        delete held;
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectCELL_QTypeInfo_BGSTESObjectREFRBindings

// @f4 0x1414444f0  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESTopic_QTypeInfo {
// Counted object; the last release deletes it.
class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    long uiRefCount;  // 0x08
};

// Status value returned by the lookup.
struct LookupStatus
{
    uint64_t value;

    explicit LookupStatus(uint32_t code) : value(0) { *reinterpret_cast<uint32_t*>(&value) = code; }
};

// Source of typed extra data (slot 9 finds the entry of one type and adds a reference to it).
class IVirtualMachine
{
public:
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk08();
    virtual bool Find(uint32_t type, ObjectTypeInfo** entry);
};

LookupStatus BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(ObjectTypeInfo** entry, uint32_t flags);

// Looks up the type 0x4e entry and returns its status, or status 1 when there is none.
LookupStatus BSScript_TypeTraits_TESTopic_QTypeInfo(IVirtualMachine* arVM)
{
    ObjectTypeInfo* pobjType = 0;
    LookupStatus status = arVM->Find(0x4e, &pobjType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&pobjType, 0) : LookupStatus(1);
    ObjectTypeInfo* object = pobjType;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
        delete object;
    return status;
}
}   // namespace ns_BSScript_TypeTraits_TESTopic_QTypeInfo

// @f4 0x141444570  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESWorldSpace_QTypeInfo_BGSTESObjectREFRBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESWorldSpace_QTypeInfo_BGSTESObjectREFRBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 74, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESWorldSpace_QTypeInfo_BGSTESObjectREFRBindings

// @f4 0x1414445f0  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_BGSEncounterZone_QTypeInfo_BGSTESObjectREFRBindings_2 {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSEncounterZone_QTypeInfo_BGSTESObjectREFRBindings_2(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 106, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSEncounterZone_QTypeInfo_BGSTESObjectREFRBindings_2

// @f4 0x141444670  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_BGSLocationRefType_QTypeInfo_BGSTESObjectREFRBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSLocationRefType_QTypeInfo_BGSTESObjectREFRBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 5, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSLocationRefType_QTypeInfo_BGSTESObjectREFRBindings

// @f4 0x1414446f0  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_BGSScene_QTypeInfo_BGSTESObjectREFRBindings_2 {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSScene_QTypeInfo_BGSTESObjectREFRBindings_2(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 126, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSScene_QTypeInfo_BGSTESObjectREFRBindings_2

// @f4 0x141444770  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_BGSVoiceType_QTypeInfo_BGSTESObjectREFRBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSVoiceType_QTypeInfo_BGSTESObjectREFRBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 101, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSVoiceType_QTypeInfo_BGSTESObjectREFRBindings

// @f4 0x1414447f0  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_TESKey_QTypeInfo_BGSTESObjectREFRBindings_2 {
struct ObjectTypeInfo {
	virtual void DeleteThis(uint32_t flags);
	long uiRefCount;
};

struct IVirtualMachine {
	virtual void Unk00();
	virtual void SetLoader();
	virtual void SetLinkedCallback();
	virtual void Update();
	virtual void UpdateTasklets();
	virtual void SetOverstressed();
	virtual void IsCompletelyFrozen();
	virtual void RegisterObjectType();
	virtual void Unk08();
	virtual bool GetEntry(uint32_t id, ObjectTypeInfo** out);
};

struct EntryResult {
	union {
		uint64_t raw;
		uint32_t code;
	};
	EntryResult(uint32_t c)
	{
		raw = 0;
		code = c;
	}
};

extern EntryResult BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(ObjectTypeInfo** entry, uint32_t flags);

EntryResult BSScript_TypeTraits_TESKey_QTypeInfo_BGSTESObjectREFRBindings_2(IVirtualMachine* arVM)
{
	ObjectTypeInfo* pobjType = 0;
	EntryResult result = arVM->GetEntry(0x2f, &pobjType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&pobjType, 0) : EntryResult(1);
	ObjectTypeInfo* held = pobjType;
	if (held && _InterlockedDecrement(&held->uiRefCount) == 0)
		held->DeleteThis(1);
	return result;
}
}   // namespace ns_BSScript_TypeTraits_TESKey_QTypeInfo_BGSTESObjectREFRBindings_2

// @f4 0x141444870  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_TESObjectCELL_QTypeInfo_BGSTESObjectREFRBindings_2 {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESObjectCELL_QTypeInfo_BGSTESObjectREFRBindings_2(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 63, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectCELL_QTypeInfo_BGSTESObjectREFRBindings_2

// @f4 0x1414448f0  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_TESWorldSpace_QTypeInfo_BGSTESObjectREFRBindings_2 {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESWorldSpace_QTypeInfo_BGSTESObjectREFRBindings_2(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 74, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESWorldSpace_QTypeInfo_BGSTESObjectREFRBindings_2

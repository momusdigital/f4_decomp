// src/f4staging/f4blk_141450000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include <utility>
#include <intrin.h>
#include <cstdint>

// @f4 0x141451030
namespace f4m_141451030 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_141451030: looks up the item for a context and hands it to a callback with two extra flags; then the script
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
void FUN_1426f0fb0(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void FUN_1426f0960(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; FUN_1426f0fb0(this, &source); }
    ~Variable() { FUN_1426f0960(this); }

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

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void FUN_142bd23c0();            // its destructor, run at exit
int FUN_142936bcc(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        FUN_142936bcc(FUN_142bd23c0);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra, bool secondExtra);

Item* FUN_141451150(ItemSource* source, void* context);

bool FUN_141451030(ItemSource* source, ItemCallback callback, bool extra, bool secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_141451150(source, context);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_141451030

// @f4 0x141451130
namespace f4m_141451130 {
void FUN_141450360(void* apThis);

void* FUN_141451130(void* apThis)
{
	FUN_141450360(apThis);
	return apThis;
}
}   // namespace f4m_141451130

// @f4 0x141451150
namespace f4m_141451150 {
struct ScriptObjectRef_141451150 {
    void* obj;
};

struct HandlePolicy_141451150 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_141451150* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_141451150* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_141451150(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x39)
void* UnpackScriptForm_141451150(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_141451150(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x39u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x39u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_141451150

// @f4 0x141451210
namespace f4m_141451210 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_141451210(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_141451210

// @f4 0x141451220
namespace f4m_141451220 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_141451220(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_141451220

// @f4 0x141451230
namespace f4m_141451230 {
bool FUN_141451230(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x50) != nullptr;
}
}   // namespace f4m_141451230

// @f4 0x141451240
namespace f4m_141451240 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_141451240(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_141451240

// @f4 0x141451250
namespace f4m_141451250 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_141451250(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_141451250

// @f4 0x141451260
namespace f4m_141451260 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_141451260(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_141451260

// @f4 0x141451270
namespace f4m_141451270 {
class NiObject {
public:
    bool FUN_141451270();

    void* vtable;
};

bool NiObject::FUN_141451270()
{
    return vtable != 0;
}
}   // namespace f4m_141451270

// @f4 0x141451280
namespace f4m_141451280 {
namespace BSScript {
struct StaticFunctionTag;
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_141450e00(BSScript::Variable& baseValue, BSScript::NativeFunction0<BSScript::StaticFunctionTag, unsigned int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141450e00(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BSScript::StaticFunctionTag, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_141451280

// @f4 0x1414512e0
namespace f4m_1414512e0 {
class TESWeather;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;
}  // namespace BSScript

void FUN_1426f0960(BSScript::Variable* variable);

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    ~Variable() { FUN_1426f0960(this); }

    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};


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

// A native Papyrus function without arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable FUN_141450360(TESWeather* value, BSScript::IVirtualMachine& vm);

namespace BSScript {

// Calls the static native function and stores its packed return value in result.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    Callback function = callback;
    R value = function(vm, stackID, 0);
    Variable packed = FUN_141450360(value, vm);
    std::swap(result.type, packed.type);
    std::swap(packed.value.raw, result.value.raw);
    return true;
}

template bool NativeFunction0<BSScript::StaticFunctionTag, TESWeather*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1414512e0

// @f4 0x141451370
namespace f4m_141451370 {
class TESWeather;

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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_141450d40(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESWeather, int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141450d40(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESWeather, int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_141451370

// @f4 0x1414514a0
namespace f4m_1414514a0 {
class TESWeather;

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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t FUN_1404de1a0(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 5 ? variable->value.raw != 0 : false;
}

bool FUN_141450f50(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESWeather, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_141450f50(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESWeather, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1414514a0

// @f4 0x141451550
namespace f4m_141451550 {
class TESWeather;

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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t FUN_1404de1a0(const BSScript::Variable* var);
bool FUN_141451030(BSScript::Variable& baseValue, void* callback, bool arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 5 ? (v->value.raw != 0) : false;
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
bool BSScript::NativeFunction2<TESWeather, void, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    bool arg1 = 0 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 0, page)) : false;
    bool arg2 = 1 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 1, page)) : false;
    return FUN_141451030(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_141451550

// @f4 0x141451650
namespace f4m_141451650 {
union ScriptType
{
    uint32_t kind;
    uint64_t encoded;
};

struct TypeInfo
{
    virtual ~TypeInfo();
    long references;
};

struct TypeRegistry;
struct TypeRegistryDispatch
{
    void* reserved[9];
    bool (*findType)(TypeRegistry* registry, uint32_t formType, TypeInfo** result);
};

struct TypeRegistry
{
    TypeRegistryDispatch* dispatch;
};

ScriptType* FUN_1426fcb40(ScriptType* result, TypeInfo* const* info, bool isArray);

ScriptType* FUN_141451650(ScriptType* result, TypeRegistry* registry)
{
    TypeInfo* info = 0;
    ScriptType resolvedType;
    ScriptType fallbackType;
    const ScriptType* selection;
    if (registry->dispatch->findType(registry, 0x39, &info))
    {
        selection = FUN_1426fcb40(&resolvedType, &info, false);
    }
    else
    {
        fallbackType.encoded = 0;
        selection = &fallbackType;
        fallbackType.kind = 1;
    }
    *result = *selection;

    TypeInfo* retainedInfo = info;
    if (retainedInfo && !_InterlockedDecrement(&retainedInfo->references))
        delete retainedInfo;
    return result;
}
}   // namespace f4m_141451650

// @f4 0x1414516d0
namespace f4m_1414516d0 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1414516d0(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 57, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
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
}   // namespace f4m_1414516d0

// @f4 0x141451750
namespace f4m_141451750 {
// Script object: its handle is read under the object's lock.
struct ScriptObject
{
    uint64_t FUN_1426ec110() const;
};

struct ScriptObjectPtr
{
    ScriptObject* object;
};

// Script variable: raw type at +0, value at +8.
struct ScriptVariable
{
    uint32_t FUN_1404de1a0() const;
    const ScriptObjectPtr& FUN_1426ef0f0() const;

    bool IsObject() const { return FUN_1404de1a0() == 1; }
};

// Maps object handles to game forms.
class ObjectHandlePolicy
{
public:
    virtual ~ObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t formType, uint64_t handle);
};

extern ObjectHandlePolicy* DAT_14671e578;

// True when the variable holds a script object bound to a form of type 0x39.
bool FUN_141451750(const ScriptVariable* variable)
{
    ScriptObject* object = 0;
    bool valid = variable->IsObject();
    if (valid)
    {
        object = variable->FUN_1426ef0f0().object;
        if (!object)
            valid = false;
    }
    if (valid && DAT_14671e578->HandleIsType(0x39, object->FUN_1426ec110()))
        return true;
    return false;
}
}   // namespace f4m_141451750

// @f4 0x1414517c0
namespace f4m_1414517c0 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 122 as "WordOfPower".  src: STRING "WordOfPower"
void FUN_1414517c0(Holder* holder)
{
    holder->sink->Report(122, "WordOfPower");
}
}   // namespace f4m_1414517c0

// @f4 0x1414517e0
namespace f4m_1414517e0 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 74 as "WorldSpace".  src: STRING "WorldSpace"
void FUN_1414517e0(Holder* holder)
{
    holder->sink->Report(74, "WorldSpace");
}
}   // namespace f4m_1414517e0

// @f4 0x141451800
namespace f4m_141451800 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_141451800(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141451800

// @f4 0x141451810
namespace f4m_141451810 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141451810(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141451810

// @f4 0x1414518a0
namespace f4m_1414518a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1414518a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1414518a0

// @f4 0x1414518c0
namespace f4m_1414518c0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_1414518c0(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1414518c0

// @f4 0x141451a60
namespace f4m_141451a60 {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void FUN_1413dde40(void* first, void* second, void* third);

bool FUN_141451a60(Holder* holder, void* value)
{
    FUN_1413dde40(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace f4m_141451a60

// @f4 0x141451c40
namespace f4m_141451c40 {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void FUN_1413dde40(void* first, void* second, void* third);

bool FUN_141451c40(Holder* holder, void* value)
{
    FUN_1413dde40(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace f4m_141451c40

// @f4 0x141451c80
namespace f4m_141451c80 {
// Stand-in for the owner: two object pointers, each resolved through the same lookup.
struct Owner
{
    void* first;
    void* second;
};

// Text buffer the formatting helper writes into; its result pointer follows the text.
struct FormatBuffer
{
    char text[0x400];
    const char* result;
    uint32_t length;
    FormatBuffer() : result(0), length(0) {}
};

extern char DAT_142d93000;
extern char DAT_142c4bb83;

void* FUN_141b41fe0(void* object);

void FUN_141b41e70(BSFixedString* target, const char* text);
void FUN_140550b00(FormatBuffer* buffer, const char* format, void* second, void* first);

// Generic: format a name from two looked-up objects, falling back to a fixed text when the result is empty.
void FUN_141451c80(Owner* owner, BSFixedString* target, void* unusedContext)
{
    FormatBuffer buffer;
    void* first = FUN_141b41fe0(owner->second);
    void* second = FUN_141b41fe0(owner->first);
    FUN_140550b00(&buffer, &DAT_142d93000, second, first);
    const char* text = buffer.result ? buffer.result : &DAT_142c4bb83;
    FUN_141b41e70(target, text);
}
}   // namespace f4m_141451c80

// @f4 0x141451e80
namespace f4m_141451e80 {
namespace BSScript { class IVirtualMachine; }
extern uint64_t DAT_145b5b6d8;   // milliseconds since the game started

namespace GameScript {

// src: STRING "GetCurrentRealTime" (native function of the script class Utility)
float st_Utility_GetCurrentRealTime(BSScript::IVirtualMachine*, unsigned int, void*)
{
    return DAT_145b5b6d8 * 0.001f;
}

}
}   // namespace f4m_141451e80

// @f4 0x141451eb0
namespace f4m_141451eb0 {
// Same code as 0x1428ca780 (matched). Original name unknown.

int FUN_141451eb0(int handle, int value)
{
    (void)handle;
    return value;
}
}   // namespace f4m_141451eb0

// @f4 0x141451f00
namespace f4m_141451f00 {
extern void* DAT_145b5be58;
extern void* DAT_145edb528;

void FUN_140024120();
void FUN_14010a0a0();
void* FUN_140516d70(void*, void*);
void* FUN_141b41fe0(void*);

void FUN_141451f00(void* object)
{
    void* result = FUN_141b41fe0(object);
    FUN_140024120();
    if (FUN_140516d70(DAT_145edb528, result) == 0) {
        void* result2 = FUN_141b41fe0(object);
        FUN_14010a0a0();
        FUN_140516d70(DAT_145b5be58, result2);
    }
}
}   // namespace f4m_141451f00

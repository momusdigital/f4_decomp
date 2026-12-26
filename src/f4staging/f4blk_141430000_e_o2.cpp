// src/f4staging/f4blk_141430000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"


// @f4 0x14143e090
namespace f4m_14143e090 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESForm* FUN_14139fc50(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_141432e50(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, unsigned int, TESForm*>::Callback callback, TESForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139fc50(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_141432e50(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectREFR, unsigned int, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143e090

// @f4 0x14143e130
namespace f4m_14143e130 {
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

struct ArgumentBlock {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t count;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern void DAT_142b57d10();

void FUN_141b41d40(BSFixedString* name, const char* text);
void FUN_142936bcc(void (*function)());
int32_t FUN_142704000(void* object, ArgumentBlock* block);
void* FUN_142704060(void* object, ArgumentBlock* block, int32_t zero, int32_t value);
void* FUN_1426ef030(void* object);
uint64_t FUN_141432fd0(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t FUN_14143e130(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
{
    int32_t value = FUN_142704000(block->object, block);
    BSFixedString* name;
    if (block->count > 0) {
        name = static_cast<BSFixedString*>(FUN_1426ef030(FUN_142704060(block->object, block, 0, value)));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, "");
            FUN_142936bcc(DAT_142b57d10);
        }
        name = &DAT_1458d4170;
    }
    return FUN_141432fd0(first, owner->handler, name, second, flag, last);
}
}   // namespace f4m_14143e130

// @f4 0x14143e200
namespace f4m_14143e200 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* FUN_14139fdd0(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_1414330a0(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, float, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_1414330a0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectREFR, float, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143e200

// @f4 0x14143e2a0
namespace f4m_14143e2a0 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
const ActorValueInfo* FUN_14143b490(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_141433170(BSScript::Variable& baseValue,
                   BSScript::NativeFunction1<TESObjectREFR, float, const ActorValueInfo*>::Callback callback,
                   const ActorValueInfo* arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14143b490(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_141433170(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectREFR, float, const ActorValueInfo*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143e2a0

// @f4 0x14143e340
namespace f4m_14143e340 {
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
    bool FUN_14143e340(Variable* self, VM* vm, uint32_t stackId, Variable* result, StackFrame* frame);
};

uint32_t FUN_142704000(Stack* stack, StackFrame* frame);
Variable* FUN_142704060(Stack* stack, StackFrame* frame, uint32_t argument, uint32_t page);
void* FUN_14139f590(Variable* value, VM* vm);
bool FUN_141433f90(Variable* self, NativeCallback callback, void* argument, VM* vm, uint32_t stackId, Variable* result);

inline void* ReadObjectArgument(StackFrame* frame, VM* vm)
{
    const uint32_t page = FUN_142704000(frame->stack, frame);
    if (frame->argumentCount > 0)
        return FUN_14139f590(FUN_142704060(frame->stack, frame, 0, page), vm);
    return 0;
}

bool NativeFunction::FUN_14143e340(Variable* self, VM* vm, uint32_t stackId, Variable* result, StackFrame* frame)
{
    void* argument = ReadObjectArgument(frame, vm);
    return FUN_141433f90(self, callback, argument, vm, stackId, result);
}
}   // namespace f4m_14143e340

// @f4 0x14143e3e0
namespace f4m_14143e3e0 {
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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
Actor* FUN_14139f290(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_141434530(BSScript::Variable& baseValue, void* callback, Actor* arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    Actor* arg1 = 0 < frame.size ? FUN_14139f290(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    return FUN_141434530(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_14143e3e0

// @f4 0x14143e480
namespace f4m_14143e480 {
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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* FUN_14139f590(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_141434620(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BGSKeyword* arg1 = 0 < frame.size ? FUN_14139f590(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    return FUN_141434620(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_14143e480

// @f4 0x14143e520
namespace f4m_14143e520 {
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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t FUN_1404de1a0(const BSScript::Variable* var);
bool FUN_141435580(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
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
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(FUN_142704060(frame.parent, &frame, 0, page)) : 0u;
    return FUN_141435580(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_14143e520

// @f4 0x14143e5d0
namespace f4m_14143e5d0 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t FUN_1404de1a0(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 4 ? variable->value.f : 0.0f;
}

bool FUN_141435660(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_141435660(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectREFR, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143e5d0

// @f4 0x14143e670
namespace f4m_14143e670 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* FUN_14139fdd0(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_141436e10(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, void, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_141436e10(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectREFR, void, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143e670

// @f4 0x14143e710
namespace f4m_14143e710 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
Actor* FUN_14139f290(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_141435d50(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, void, Actor*>::Callback callback, Actor* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139f290(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_141435d50(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectREFR, void, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143e710

// @f4 0x14143e7b0
namespace f4m_14143e7b0 {
// BSScript::TypeTraits<BGSLocation *>::ExtractFromVariable  // src: PDB 1.10.155
__int64 FUN_1413a90c0(__int64 aVariable, __int64 aVM);

// BSScript::NativeFunction1<TESObjectREFR,void,BGSLocation *>::CallStub  // src: PDB 1.10.155
__int64 FUN_1414364a0(__int64 aSelf, __int64 pStub, __int64 aArg, __int64 aVM, unsigned int aStackID, __int64 aRetVal);

// BSScript::Stack::GetPageForFrame  // src: PDB 1.10.155
int FUN_142704000(__int64 aStack, const struct StackFrame *aFrame);

// BSScript::Stack::GetStackFrameVariable  // src: PDB 1.10.155
__int64 FUN_142704060(__int64 aStack, const struct StackFrame *aFrame, int aIndex, int aPage);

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

__int64 FUN_14143e7b0(NativeFunction *self, __int64 arSelf, __int64 arVM,
                      unsigned int auiStackID, __int64 arRetVal, const StackFrame *frame)
{
    int page = FUN_142704000(frame->rkParent, frame);
    __int64 location;
    if (frame->uiSize > 0)
    {
        __int64 variable = FUN_142704060(frame->rkParent, frame, 0, page);
        location = FUN_1413a90c0(variable, arVM);
    }
    else
    {
        location = 0;
    }
    return FUN_1414364a0(arSelf, self->pStub, location, arVM, auiStackID, arRetVal);
}
}   // namespace f4m_14143e7b0

// @f4 0x14143e850
namespace f4m_14143e850 {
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

uint32_t FUN_142704000(StackFrameOwner* owner, StackFrame* frame);
Variable* FUN_142704060(StackFrameOwner* owner, StackFrame* frame, uint32_t index, uint32_t pageHint);
BGSMessage* FUN_1413b0970(Variable* variable, VirtualMachine* vm);
bool FUN_141436680(void* result, MessageFunction function, BGSMessage* message, VirtualMachine* vm, uint32_t stackId,
                   void* self);

// Native script function taking one BGSMessage argument.
struct MessageNativeFunction
{
    uint8_t header[0x50];
    MessageFunction function;  // 0x50

    bool FUN_14143e850(void* result, VirtualMachine* vm, uint32_t stackId, void* self, StackFrame* frame);
};

// Unpacks the message argument from the frame (null when absent) and calls the native function.
bool MessageNativeFunction::FUN_14143e850(void* result, VirtualMachine* vm, uint32_t stackId, void* self,
                                          StackFrame* frame)
{
    uint32_t pageHint = FUN_142704000(frame->owner, frame);
    BGSMessage* message;
    if (frame->argumentCount > 0)
        message = FUN_1413b0970(FUN_142704060(frame->owner, frame, 0, pageHint), vm);
    else
        message = 0;
    return FUN_141436680(result, function, message, vm, stackId, self);
}
}   // namespace f4m_14143e850

// @f4 0x14143e8f0
namespace f4m_14143e8f0 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESForm* FUN_14139fc50(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_141436a90(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, void, TESForm*>::Callback callback, TESForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139fc50(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_141436a90(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectREFR, void, TESForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143e8f0

// @f4 0x14143e990
namespace f4m_14143e990 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t FUN_1404de1a0(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 5 ? variable->value.raw != 0 : false;
}

bool FUN_141437b20(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_141437b20(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectREFR, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143e990

// @f4 0x14143ea40
namespace f4m_14143ea40 {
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

struct ArgumentBlock {
    void* object;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t count;
};

extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern void DAT_142b57d10();

void FUN_141b41d40(BSFixedString* name, const char* text);
void FUN_142936bcc(void (*function)());
int32_t FUN_142704000(void* object, ArgumentBlock* block);
void* FUN_142704060(void* object, ArgumentBlock* block, int32_t zero, int32_t value);
void* FUN_1426ef030(void* object);
uint64_t FUN_141437f20(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t FUN_14143ea40(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
{
    int32_t value = FUN_142704000(block->object, block);
    BSFixedString* name;
    if (block->count > 0) {
        name = static_cast<BSFixedString*>(FUN_1426ef030(FUN_142704060(block->object, block, 0, value)));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, "");
            FUN_142936bcc(DAT_142b57d10);
        }
        name = &DAT_1458d4170;
    }
    return FUN_141437f20(first, owner->handler, name, second, flag, last);
}
}   // namespace f4m_14143ea40

// @f4 0x14143eb10
namespace f4m_14143eb10 {
struct ScriptFrame;
struct ScriptTarget;
struct ScriptReference;
struct ScriptResult;

struct ScriptVariable
{
    uint32_t type;
    uint32_t unk04;
    float floatValue;
};

struct ScriptStack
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

uint32_t FUN_142704000(ScriptFrame* frame, ScriptStack* stack);
ScriptVariable* FUN_142704060(ScriptFrame* frame, ScriptStack* stack, uint32_t flags, uint32_t index);
uint32_t FUN_1404de1a0(ScriptVariable* variable);
ScriptResult* FUN_141438460(ScriptReference* self, ScriptTarget* target, float amount, void* extra,
                            uint32_t selector, void* context);

inline float ReadFloatArgument(ScriptStack* stack, uint32_t index)
{
    if (stack->argumentCount > 0)
    {
        ScriptVariable* variable = FUN_142704060(stack->frame, stack, 0, index);
        if (FUN_1404de1a0(variable) == 4)
            return variable->floatValue;
    }
    return 0.0f;
}

ScriptResult* FUN_14143eb10(NativeFunctionState* state, ScriptReference* self, void* extra, uint32_t selector,
                            void* context, ScriptStack* stack)
{
    uint32_t index = FUN_142704000(stack->frame, stack);
    return FUN_141438460(self, state->target, ReadFloatArgument(stack, index), extra, selector, context);
}
}   // namespace f4m_14143eb10

// @f4 0x14143ebb0
namespace f4m_14143ebb0 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESObjectREFR* FUN_14139fdd0(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_141439570(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, bool, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_141439570(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectREFR, bool, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143ebb0

// @f4 0x14143ec50
namespace f4m_14143ec50 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
Actor* FUN_14139f290(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_1414387d0(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, bool, Actor*>::Callback callback, Actor* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139f290(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_1414387d0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectREFR, bool, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143ec50

// @f4 0x14143ecf0
namespace f4m_14143ecf0 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* FUN_14139f590(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_141438c20(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, bool, BGSKeyword*>::Callback callback, BGSKeyword* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139f590(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_141438c20(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectREFR, bool, BGSKeyword*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143ecf0

// @f4 0x14143ed90
namespace f4m_14143ed90 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSLocationRefType* FUN_1413ade50(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_141439090(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, bool, BGSLocationRefType*>::Callback callback, BGSLocationRefType* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_1413ade50(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_141439090(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectREFR, bool, BGSLocationRefType*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143ed90

// @f4 0x14143ee30
namespace f4m_14143ee30 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t FUN_1404de1a0(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 5 ? variable->value.raw != 0 : false;
}

bool FUN_141439e90(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESObjectREFR, bool, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_141439e90(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESObjectREFR, bool, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143ee30

// @f4 0x14143eee0
namespace f4m_14143eee0 {
struct BSFixedString_14143eee0 { const char* data; };

struct Variable_14143eee0 {
    uint64_t type;
    union {
        int32_t intVal;
        uint32_t uintVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_14143eee0 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;

    uint32_t GetSize() const { return size; }
    void* GetParent() const { return parent; }
};

struct NativeFunction_14143eee0 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_14143eee0& self,
        void* vm,
        uint32_t stackId,
        Variable_14143eee0& outResult,
        const StackFrame_14143eee0& frame) const;
};

extern "C" {
uint32_t __fastcall FUN_142704000(void* parent, const StackFrame_14143eee0* frame);
Variable_14143eee0* __fastcall FUN_142704060(void* parent, const StackFrame_14143eee0* frame, uint32_t idx, uint32_t baseIdx);
const BSFixedString_14143eee0* __fastcall FUN_1426ef030(const Variable_14143eee0* var);
void __fastcall FUN_141b41d40(BSFixedString_14143eee0* dst, const char* src);
int __fastcall FUN_142936bcc(void (*fn)());
void* __fastcall FUN_14139fc50(const Variable_14143eee0* var, void* vm);
bool __fastcall FUN_1414352e0(Variable_14143eee0* self, void* callback, const BSFixedString_14143eee0* a0, void* a1, void* vm, uint32_t stackId, Variable_14143eee0* outResult);
extern BSFixedString_14143eee0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*DAT_142b57d10)();
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x14143eee0
bool NativeFunction_14143eee0::MarshallAndDispatch(
    Variable_14143eee0& self,
    void* vm,
    uint32_t stackId,
    Variable_14143eee0& outResult,
    const StackFrame_14143eee0& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.GetParent(), &frame);

    const BSFixedString_14143eee0* a0;
    if (0 < frame.GetSize()) {
        a0 = FUN_1426ef030(FUN_142704060(frame.GetParent(), &frame, 0, baseIdx));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
            FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142b57d10));
        }
        a0 = &DAT_1458d4170;
    }

    void* a1;
    if (1 < frame.GetSize()) {
        a1 = FUN_14139fc50(FUN_142704060(frame.GetParent(), &frame, 1, baseIdx), vm);
    } else {
        a1 = 0;
    }

    return FUN_1414352e0(&self, this->callback, a0, a1, vm, stackId, &outResult);
}
}   // namespace f4m_14143eee0

// @f4 0x14143eff0
namespace f4m_14143eff0 {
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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t FUN_1404de1a0(const BSScript::Variable* var);
Actor* FUN_14139f290(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_141435f30(BSScript::Variable& baseValue, void* callback, Actor* arg1, float arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 4 ? v->value.f : 0.0f;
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
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    Actor* arg1 = 0 < frame.size ? FUN_14139f290(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    float arg2 = 1 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 1, page)) : 0.0f;
    return FUN_141435f30(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_14143eff0

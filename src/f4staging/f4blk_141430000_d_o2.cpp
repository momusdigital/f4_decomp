// src/f4staging/f4blk_141430000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"


// @f4 0x14143d050
namespace f4m_14143d050 {
struct ScriptStack;
struct ScriptValue;
struct ScriptVM;
struct TESObjectREFR;
struct TESWorldSpace;

struct ScriptFrame
{
    ScriptStack* stack;
};

typedef TESWorldSpace* (*NativeCallback)(ScriptVM* vm, uint32_t stackId, TESObjectREFR* object);

struct NativeScriptCall
{
    uint8_t functionMetadata[0x50];
    NativeCallback callback;
};

uint32_t FUN_142704000(ScriptStack* stack, ScriptFrame* frame);
bool FUN_1414341b0(ScriptValue* self, NativeCallback callback, ScriptVM* vm,
                   uint32_t stackId, ScriptValue* result);

bool FUN_14143d050(NativeScriptCall* call, ScriptValue* self, ScriptVM* vm,
                   uint32_t stackId, ScriptValue* result, ScriptFrame* frame)
{
    FUN_142704000(frame->stack, frame);
    return FUN_1414341b0(self, call->callback, vm, stackId, result);
}
}   // namespace f4m_14143d050

// @f4 0x14143d0b0
namespace f4m_14143d0b0 {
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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_141434450(BSScript::Variable& baseValue, void* callback, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141434450(baseValue, callback, vm, stackID, result);
}
}   // namespace f4m_14143d0b0

// @f4 0x14143d110
namespace f4m_14143d110 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_141434c80(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141434c80(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESObjectREFR, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143d110

// @f4 0x14143d170
namespace f4m_14143d170 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool FUN_141437e60(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectREFR, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_141437e60(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESObjectREFR, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143d170

// @f4 0x14143d1d0
namespace f4m_14143d1d0 {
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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t FUN_1404de1a0(const BSScript::Variable* var);
BGSKeyword* FUN_14139f590(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSLocation* FUN_1413a90c0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSMessage* FUN_1413b0970(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSListForm* FUN_1413cc1d0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_141432d10(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BGSMessage* arg2, BGSLocation* arg3, BGSListForm* arg4, BGSListForm* arg5, bool arg6, bool arg7, bool arg8, bool arg9, bool arg10, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 5 ? (v->value.raw != 0) : false;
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
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BGSKeyword* arg1 = 0 < frame.size ? FUN_14139f590(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    BGSMessage* arg2 = 1 < frame.size ? FUN_1413b0970(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    BGSLocation* arg3 = 2 < frame.size ? FUN_1413a90c0(FUN_142704060(frame.parent, &frame, 2, page), vm) : nullptr;
    BGSListForm* arg4 = 3 < frame.size ? FUN_1413cc1d0(FUN_142704060(frame.parent, &frame, 3, page), vm) : nullptr;
    BGSListForm* arg5 = 4 < frame.size ? FUN_1413cc1d0(FUN_142704060(frame.parent, &frame, 4, page), vm) : nullptr;
    bool arg6 = 5 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 5, page)) : false;
    bool arg7 = 6 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 6, page)) : false;
    bool arg8 = 7 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 7, page)) : false;
    bool arg9 = 8 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 8, page)) : false;
    bool arg10 = 9 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 9, page)) : false;
    return FUN_141432d10(baseValue, callback, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, vm, stackID, result);
}
}   // namespace f4m_14143d1d0

// @f4 0x14143d4c0
namespace f4m_14143d4c0 {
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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t FUN_1404de1a0(const BSScript::Variable* var);
BGSKeyword* FUN_14139f590(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSLocation* FUN_1413a90c0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSMessage* FUN_1413b0970(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSListForm* FUN_1413cc1d0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_141438dd0(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BGSMessage* arg2, BGSLocation* arg3, BGSListForm* arg4, BGSListForm* arg5, bool arg6, bool arg7, bool arg8, bool arg9, bool arg10, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 5 ? (v->value.raw != 0) : false;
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
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BGSKeyword* arg1 = 0 < frame.size ? FUN_14139f590(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    BGSMessage* arg2 = 1 < frame.size ? FUN_1413b0970(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    BGSLocation* arg3 = 2 < frame.size ? FUN_1413a90c0(FUN_142704060(frame.parent, &frame, 2, page), vm) : nullptr;
    BGSListForm* arg4 = 3 < frame.size ? FUN_1413cc1d0(FUN_142704060(frame.parent, &frame, 3, page), vm) : nullptr;
    BGSListForm* arg5 = 4 < frame.size ? FUN_1413cc1d0(FUN_142704060(frame.parent, &frame, 4, page), vm) : nullptr;
    bool arg6 = 5 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 5, page)) : false;
    bool arg7 = 6 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 6, page)) : false;
    bool arg8 = 7 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 7, page)) : false;
    bool arg9 = 8 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 8, page)) : false;
    bool arg10 = 9 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 9, page)) : false;
    return FUN_141438dd0(baseValue, callback, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, vm, stackID, result);
}
}   // namespace f4m_14143d4c0

// @f4 0x14143d7b0
namespace f4m_14143d7b0 {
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
extern unsigned FUN_142704000(Stack *, const StackFrame *);
extern Variable *FUN_142704060(Stack *, const StackFrame *, unsigned, unsigned);
extern unsigned FUN_1404de1a0(const Variable *);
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
extern bool FUN_141437020(Variable &, DispatchFunction::Callback,
                          TESObjectREFR *, float, float, float, float, float,
                          float, float, float, int, float, IVirtualMachine &,
                          unsigned, Variable &);
extern TESObjectREFR *FUN_14139fdd0(Variable *, IVirtualMachine *);

static inline int readInteger(const Variable *argument) {
  if (FUN_1404de1a0(argument) == 3)
    return argument->value.integer;
  return 0;
}
static inline float readFloat(const Variable *argument) {
  float value;
  if (FUN_1404de1a0(argument) == 4)
    value = argument->value.number;
  else
    value = 0.0f;
  return value;
}
static inline float unpack(const StackFrame &frame, unsigned index,
                           unsigned page) {
  return index < frame.size
             ? readFloat(FUN_142704060(frame.parent, &frame, index, page))
             : 0.0f;
}
static inline TESObjectREFR *unpackReference(const StackFrame &frame,
                                             unsigned index, unsigned page,
                                             IVirtualMachine &vm) {
  return index < frame.size
             ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, index, page),
                             &vm)
             : 0;
}
// src: RTTI, native dispatch slot 22 of the TESObjectREFR specialization.
template <>
bool DispatchFunction::MarshallAndDispatch(Variable &base, IVirtualMachine &vm,
                                           unsigned stackID, Variable &result,
                                           const StackFrame &frame) const {
  unsigned page = FUN_142704000(frame.parent, &frame);
  TESObjectREFR *reference = unpackReference(frame, 0, page, vm);
  float first = unpack(frame, 1, page);
  float second = unpack(frame, 2, page);
  float third = unpack(frame, 3, page);
  float fourth = unpack(frame, 4, page);
  float fifth = unpack(frame, 5, page);
  float sixth = unpack(frame, 6, page);
  float seventh = unpack(frame, 7, page);
  float eighth = unpack(frame, 8, page);
  int ninth = 9 < frame.size
                  ? readInteger(FUN_142704060(frame.parent, &frame, 9, page))
                  : 0;
  float tenth = unpack(frame, 10, page);
  return FUN_141437020(base, callback, reference, first, second, third, fourth,
                       fifth, sixth, seventh, eighth, ninth, tenth, vm, stackID,
                       result);
}
}   // namespace f4m_14143d7b0

// @f4 0x14143db30
namespace f4m_14143db30 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSMod::Attachment::Mod* FUN_14143b310(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_141436760(BSScript::Variable& baseValue, BSScript::NativeFunction1<GameScript::RefrOrInventoryObj, void, BGSMod::Attachment::Mod*>::Callback callback, BGSMod::Attachment::Mod* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14143b310(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_141436760(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<GameScript::RefrOrInventoryObj, void, BGSMod::Attachment::Mod*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143db30

// @f4 0x14143dbd0
namespace f4m_14143dbd0 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
const BGSKeyword* FUN_14143b550(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_1414376f0(BSScript::Variable& baseValue, BSScript::NativeFunction1<GameScript::RefrOrInventoryObj, void, const BGSKeyword*>::Callback callback, const BGSKeyword* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14143b550(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_1414376f0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<GameScript::RefrOrInventoryObj, void, const BGSKeyword*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143dbd0

// @f4 0x14143dc70
namespace f4m_14143dc70 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t FUN_1404de1a0(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 5 ? variable->value.raw != 0 : false;
}

bool FUN_141437980(BSScript::Variable& baseValue, BSScript::NativeFunction1<GameScript::RefrOrInventoryObj, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_141437980(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<GameScript::RefrOrInventoryObj, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143dc70

// @f4 0x14143dd20
namespace f4m_14143dd20 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* FUN_14139f590(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_141438ab0(BSScript::Variable& baseValue, BSScript::NativeFunction1<GameScript::RefrOrInventoryObj, bool, BGSKeyword*>::Callback callback, BGSKeyword* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139f590(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_141438ab0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<GameScript::RefrOrInventoryObj, bool, BGSKeyword*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143dd20

// @f4 0x14143ddc0
namespace f4m_14143ddc0 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSListForm* FUN_1413cc1d0(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_141438f20(BSScript::Variable& baseValue, BSScript::NativeFunction1<GameScript::RefrOrInventoryObj, bool, BGSListForm*>::Callback callback, BGSListForm* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_1413cc1d0(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_141438f20(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<GameScript::RefrOrInventoryObj, bool, BGSListForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143ddc0

// @f4 0x14143de60
namespace f4m_14143de60 {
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

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t FUN_1404de1a0(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 5 ? variable->value.raw != 0 : false;
}

bool FUN_141439d20(BSScript::Variable& baseValue, BSScript::NativeFunction1<GameScript::RefrOrInventoryObj, bool, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_141439d20(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<GameScript::RefrOrInventoryObj, bool, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_14143de60

// @f4 0x14143df10
namespace f4m_14143df10 {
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
uint64_t FUN_141432930(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t FUN_14143df10(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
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
    return FUN_141432930(first, owner->handler, name, second, flag, last);
}
}   // namespace f4m_14143df10

// @f4 0x14143dfe0
namespace f4m_14143dfe0 {
// Minimal stand-ins for the script VM structures this stub reads.  src: PDB 1.10.155
struct ScriptVariable {
    uint32_t VarType;      // offset 0
    uint32_t pad04;
    int uiValue;           // offset 8
};

struct ScriptStackFrame {
    void* rkParent;        // offset 0
    unsigned char pad08[0x30];
    uint32_t uiSize;       // offset 0x38
};

// Callees.  src: PDB 1.10.155
uint32_t FUN_142704000(void* parent, void* frame);  // BSScript::Stack::GetPageForFrame
ScriptVariable* FUN_142704060(void* parent, void* frame, int index, uint32_t page);  // BSScript::Stack::GetStackFrameVariable
int FUN_1404de1a0(const void* varType);  // BSScript::TypeInfo::GetRawType
bool FUN_141432b80(void* arSelf, void* pStub, int uiValue, void* arVM, uint32_t auiStackID, void* arRetVal);  // CallStub

// The bound native function object; its stub pointer lives at 0x50.  src: PDB 1.10.155
struct NativeFunctionBinding {
    unsigned char pad00[0x50];
    void* pStub;           // offset 0x50
};

// BSScript::NativeFunction1<TESObjectREFR,unsigned int,unsigned int>::MarshallAndDispatch  src: PDB 1.10.155
bool FUN_14143dfe0(NativeFunctionBinding* self, void* arSelf, void* arVM, uint32_t auiStackID, void* arRetVal, ScriptStackFrame* arStackFrame)
{
    uint32_t page = FUN_142704000(arStackFrame->rkParent, arStackFrame);
    int uiValue;
    if (arStackFrame->uiSize > 0) {
        ScriptVariable* var = FUN_142704060(arStackFrame->rkParent, arStackFrame, 0, page);
        if (FUN_1404de1a0(&var->VarType) == 3) {
            int raw = var->uiValue;
            uiValue = raw < 0 ? 0 : raw;
        } else {
            uiValue = 0;
        }
    } else {
        uiValue = 0;
    }
    return FUN_141432b80(arSelf, self->pStub, uiValue, arVM, auiStackID, arRetVal);
}
}   // namespace f4m_14143dfe0

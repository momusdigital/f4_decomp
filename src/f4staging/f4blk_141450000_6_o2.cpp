// src/f4staging/f4blk_141450000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"


// @f4 0x141456060
namespace f4m_141456060 {
// src: reasoned name unknown; kept as the placeholder.

struct Type141456060
{
    uint64_t raw;
    Type141456060(uint32_t t) : raw(0) { *(uint32_t*)&raw = t; }
};

struct Var141456060
{
    Type141456060 type;
    uint64_t value;
    Var141456060(Type141456060 t) : type(t), value(0) {}
};

int FUN_1404de1a0(Var141456060* var);
void FUN_1426f0960(Var141456060* var);

typedef bool (*Fn141456060)(void* obj, uint32_t a, uint32_t b, uint32_t c);

bool FUN_141456060(void* unused, Fn141456060 fn, uint32_t arg3, void* obj, uint32_t arg5, Var141456060* out)
{
    bool r = fn(obj, arg5, 0, arg3);
    Var141456060 tmp(Type141456060(5));
    if (FUN_1404de1a0(&tmp) == 5)
        tmp.value = r != 0;
    uint64_t a = out->type.raw;
    out->type.raw = tmp.type.raw;
    uint64_t b = out->value;
    tmp.type.raw = a;
    uint64_t v = tmp.value;
    tmp.value = b;
    out->value = v;
    FUN_1426f0960(&tmp);
    return true;
}
}   // namespace f4m_141456060

// @f4 0x141456100
namespace f4m_141456100 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_141451c80(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_141456100(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_141451c80(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_141456100

// @f4 0x141456180
namespace f4m_141456180 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_141456180(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_141456180

// @f4 0x141456190
namespace f4m_141456190 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_141456190(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_141456190

// @f4 0x1414561a0
namespace f4m_1414561a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1414561a0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1414561a0

// @f4 0x1414561b0
namespace f4m_1414561b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1414561b0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1414561b0

// @f4 0x1414561c0
namespace f4m_1414561c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1414561c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1414561c0

// @f4 0x1414561d0
namespace f4m_1414561d0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1414561d0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1414561d0

// @f4 0x1414561e0
namespace f4m_1414561e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1414561e0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1414561e0

// @f4 0x1414561f0
namespace f4m_1414561f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1414561f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1414561f0

// @f4 0x141456200
namespace f4m_141456200 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_141456200(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_141456200

// @f4 0x141456210
namespace f4m_141456210 {
class BSFixedString;

namespace BSScript {

struct StaticFunctionTag;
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
bool FUN_141455ae0(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(FUN_142704060(frame.parent, &frame, 0, page)) : 0u;
    return FUN_141455ae0(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_141456210

// @f4 0x1414562c0
namespace f4m_1414562c0 {
class BSFixedString;
namespace BSScript {
struct StaticFunctionTag;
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

inline float UnpackFloat(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 4 ? variable->value.f : 0.0f;
}

bool FUN_141455b80(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_141455b80(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, BSFixedString, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1414562c0

// @f4 0x141456360
namespace f4m_141456360 {
namespace BSScript {

struct StaticFunctionTag;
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
bool FUN_141456060(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(FUN_142704060(frame.parent, &frame, 0, page)) : 0u;
    return FUN_141456060(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_141456360

// @f4 0x141456410
namespace f4m_141456410 {
namespace BSScript
{
class IVirtualMachine;
class StackFrame;

class Variable;

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

struct StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};

} // namespace Internal

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;

    unsigned __int64 uiData;
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    ~Variable() { Cleanup(); }

    void Swap(Variable& arOther)
    {
        TypeInfo kType = varType;
        varType = arOther.varType;
        arOther.varType = kType;
        unsigned __int64 uiValue = value.u;
        value.u = arOther.value.u;
        arOther.value.u = uiValue;
    }

    TypeInfo varType;
    union
    {
        int i;
        float f;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::Stack)
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// src: PC_PDB_2019 (BSScript::StackFrame)
class StackFrame
{
public:
    Stack* pParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T> struct TypeTraits;

template <> struct TypeTraits<int>
{
    static int ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kInt)
            return arVar.value.i;
        return 0;
    }
    static int GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0;
    }
};

// src: PC_PDB_2019 (NativeFunction2)
template <class Self, class R, class A1, class A2> class NativeFunction2
{
public:
    struct DummyStruct
    {
    };

    template <class SR, class SA1, class SA2, int N, class D> class StubHandler
    {
    public:
        static bool CallStub(Variable& arSelf, SR (*apStub)(IVirtualMachine*, unsigned int, void*, SA1, SA2), SA1 aArg1, SA2 aArg2, Internal::VirtualMachine* apVM, unsigned int auiStackID,
                             Variable& arRetVal);
    };

    typedef StubHandler<R, A1, A2, 1, DummyStruct> Handler;

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    R (*pStub)(IVirtualMachine*, unsigned int, void*, A1, A2);
};

// src: PC_PDB_2019 0x141456410
template <>
bool NativeFunction2<StaticFunctionTag, int, int, int>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.pParent->GetPageForFrame(&arStackFrame);
    int p1 = TypeTraits<int>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    int p2 = TypeTraits<int>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    return Handler::CallStub(arSelf, pStub, p1, p2, &arVM, auiStackID, arRetVal);
}
} // namespace BSScript
}   // namespace f4m_141456410

// @f4 0x141456500
namespace f4m_141456500 {
// A script function written against the native-function template: it is handed the caller's
// argument block, reads the two interned names the script passed, and invokes the function it
// wraps with them.  A name the caller left out reads as the shared empty name, not as null.
class StringTable;    // the caller's interned-string table; only passed to the accessors
class ScriptValue;    // one argument slot; this function only ever moves the pointer around

struct CallArguments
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
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
BSFixedString* FUN_141b41d40(BSFixedString* self, const char* text);   // intern a name
void FUN_142b57d10();                                                 // lets go of that name
void FUN_142936bcc(void (*cleanup)());                                // run cleanup at exit

unsigned int FUN_142704000(StringTable* strings, const void* text);
ScriptValue* FUN_142704060(StringTable* strings, const void* text, unsigned int argument,
                           unsigned int pool);
const BSFixedString* FUN_1426ef030(ScriptValue* value);

void FUN_141455c20(void* caller, void* function, const BSFixedString* firstName,
                   const BSFixedString* secondName, void* argumentBlock,
                   unsigned int argumentCount, void* result);
}

void FUN_141456500(NativeFunctionHandler* self, void* caller, void* argumentBlock,
                   unsigned int argumentCount, void* result, const CallArguments* arguments)
{
    const BSFixedString* firstName;
    const BSFixedString* secondName;
    unsigned int pool = FUN_142704000(arguments->strings, arguments);

    if (arguments->argumentCount > 0)
    {
        firstName = FUN_1426ef030(FUN_142704060(arguments->strings, arguments, 0, pool));
    }
    else
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, "");
            FUN_142936bcc(FUN_142b57d10);
        }
        firstName = &DAT_1458d4170;
    }

    if (arguments->argumentCount > 1)
    {
        secondName = FUN_1426ef030(FUN_142704060(arguments->strings, arguments, 1, pool));
    }
    else
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, "");
            FUN_142936bcc(FUN_142b57d10);
        }
        secondName = &DAT_1458d4170;
    }

    FUN_141455c20(caller, self->function, firstName, secondName, argumentBlock, argumentCount,
                  result);
}
}   // namespace f4m_141456500

// @f4 0x141456640
namespace f4m_141456640 {
struct BSFixedString_141456640 {
    void* unk00;                     
};

struct Item_141456640 {
    void* unk00;                     
    void* unk08;                     
};

struct Container_141456640 {
    void* unk00;                     
    uint8_t unk08[0x30];             
    uint32_t unk38;                  
};

struct Source_141456640 {
    uint8_t unk00[0x50];             
    void* unk50;                     
};

extern BSFixedString_141456640 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern char DAT_142b57d10;

void FUN_141b41d40(BSFixedString_141456640* self, const char* text);
uint32_t FUN_142704000(void* obj, Container_141456640* container);
Item_141456640* FUN_142704060(void* obj, Container_141456640* container, uint32_t which, uint32_t index);
BSFixedString_141456640* FUN_1426ef030(Item_141456640* item);
void FUN_142936bcc(void* obj);
uint32_t FUN_1404de1a0(Item_141456640* item);
void FUN_141455ec0(void* a, void* b, BSFixedString_141456640* name, bool flag, void* c, uint32_t d, void* e);

void FUN_141456640(Source_141456640* source, void* arg2, void* arg3, uint32_t arg4, void* arg5, Container_141456640* container)
{
    uint32_t index = FUN_142704000(container->unk00, container);

    BSFixedString_141456640* name;
    if (container->unk38 > 0)
    {
        name = FUN_1426ef030(FUN_142704060(container->unk00, container, 0, index));
    }
    else
    {
        name = &DAT_1458d4170;
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b57d10);
        }
    }

    bool flag;
    if (container->unk38 > 1)
    {
        Item_141456640* item = FUN_142704060(container->unk00, container, 1, index);
        if (FUN_1404de1a0(item) == 5)
            flag = item->unk08 != 0;
        else
            flag = false;
    }
    else
        flag = false;

    FUN_141455ec0(arg2, source->unk50, name, flag, arg3, arg4, arg5);
}
}   // namespace f4m_141456640

// @f4 0x141456760
namespace f4m_141456760 {
struct BSFixedString_141456760 { const char* data; };

struct Variable_141456760 {
    uint64_t type;
    union {
        int32_t intVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_141456760 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction_141456760 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_141456760& self,
        void* vm,
        uint32_t stackId,
        Variable_141456760& outResult,
        const StackFrame_141456760& frame) const;
};

extern "C" {
uint32_t FUN_142704000(void* parent, const StackFrame_141456760* frame);
const Variable_141456760* FUN_142704060(void* parent, const StackFrame_141456760* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString_141456760 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*DAT_142b57d10)();
const BSFixedString_141456760* FUN_1426ef030(const Variable_141456760* var);
void FUN_141b41d40(BSFixedString_141456760* dst, const char* src);
int FUN_142936bcc(void (*fn)());
void FUN_1413e33b0(Variable_141456760* out, const StackFrame_141456760* frame, uint32_t idx, uint32_t baseIdx, void* vm);
void FUN_1426f0fb0(Variable_141456760* dst, const Variable_141456760* src);
void FUN_1426f0960(Variable_141456760* var);
bool FUN_141455db0(Variable_141456760* self, void* callback, const BSFixedString_141456760* a0, const BSFixedString_141456760* a1, Variable_141456760* a2, void* vm, uint32_t stackId, Variable_141456760* outResult);
}

static inline const BSFixedString_141456760* UnpackString_141456760(const StackFrame_141456760& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return FUN_1426ef030(FUN_142704060(frame.parent, &frame, idx, baseIdx));
    }
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142b57d10));
    }
    return &DAT_1458d4170;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x141456760
bool NativeFunction_141456760::MarshallAndDispatch(
    Variable_141456760& self,
    void* vm,
    uint32_t stackId,
    Variable_141456760& outResult,
    const StackFrame_141456760& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.parent, &frame);
    const BSFixedString_141456760* a0 = UnpackString_141456760(frame, 0, baseIdx);
    const BSFixedString_141456760* a1 = UnpackString_141456760(frame, 1, baseIdx);
    Variable_141456760 rawArr2;
    FUN_1413e33b0(&rawArr2, &frame, 2, baseIdx, vm);
    Variable_141456760 copyArr2;
    copyArr2.type = 0;
    copyArr2.raw = 0;
    *reinterpret_cast<uint32_t*>(&copyArr2.type) = 0;
    FUN_1426f0fb0(&copyArr2, &rawArr2);
    bool ok = FUN_141455db0(&self, this->callback, a0, a1, &copyArr2, vm, stackId, &outResult);
    FUN_1426f0960(&rawArr2);
    return ok;
}
}   // namespace f4m_141456760

// @f4 0x141456900
namespace f4m_141456900 {
struct BSFixedString_141456900 { const char* data; };

struct Variable_141456900 {
    uint64_t type;
    union {
        int32_t intVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_141456900 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction_141456900 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_141456900& self,
        void* vm,
        uint32_t stackId,
        Variable_141456900& outResult,
        const StackFrame_141456900& frame) const;
};

extern "C" {
uint32_t FUN_142704000(void* parent, const StackFrame_141456900* frame);
const Variable_141456900* FUN_142704060(void* parent, const StackFrame_141456900* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString_141456900 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*DAT_142b57d10)();
const BSFixedString_141456900* FUN_1426ef030(const Variable_141456900* var);
void FUN_141b41d40(BSFixedString_141456900* dst, const char* src);
int FUN_142936bcc(void (*fn)());
void FUN_1413e33b0(Variable_141456900* out, const StackFrame_141456900* frame, uint32_t idx, uint32_t baseIdx, void* vm);
void FUN_1426f0fb0(Variable_141456900* dst, const Variable_141456900* src);
void FUN_1426f0960(Variable_141456900* var);
bool FUN_141455f70(Variable_141456900* self, void* callback, const BSFixedString_141456900* a0, const BSFixedString_141456900* a1, Variable_141456900* a2, void* vm, uint32_t stackId, Variable_141456900* outResult);
}

static inline const BSFixedString_141456900* UnpackString_141456900(const StackFrame_141456900& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return FUN_1426ef030(FUN_142704060(frame.parent, &frame, idx, baseIdx));
    }
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142b57d10));
    }
    return &DAT_1458d4170;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x141456900
bool NativeFunction_141456900::MarshallAndDispatch(
    Variable_141456900& self,
    void* vm,
    uint32_t stackId,
    Variable_141456900& outResult,
    const StackFrame_141456900& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.parent, &frame);
    const BSFixedString_141456900* a0 = UnpackString_141456900(frame, 0, baseIdx);
    const BSFixedString_141456900* a1 = UnpackString_141456900(frame, 1, baseIdx);
    Variable_141456900 rawArr2;
    FUN_1413e33b0(&rawArr2, &frame, 2, baseIdx, vm);
    Variable_141456900 copyArr2;
    copyArr2.type = 0;
    copyArr2.raw = 0;
    *reinterpret_cast<uint32_t*>(&copyArr2.type) = 0;
    FUN_1426f0fb0(&copyArr2, &rawArr2);
    bool ok = FUN_141455f70(&self, this->callback, a0, a1, &copyArr2, vm, stackId, &outResult);
    FUN_1426f0960(&rawArr2);
    return ok;
}
}   // namespace f4m_141456900

// @f4 0x141456aa0
namespace f4m_141456aa0 {
struct BSFixedString_141456aa0 { const char* data; };

struct Variable_141456aa0 {
    uint64_t type;
    union {
        int32_t intVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_141456aa0 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction_141456aa0 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_141456aa0& self,
        void* vm,
        uint32_t stackId,
        Variable_141456aa0& outResult,
        const StackFrame_141456aa0& frame) const;
};

extern "C" {
uint32_t FUN_142704000(void* parent, const StackFrame_141456aa0* frame);
const Variable_141456aa0* FUN_142704060(void* parent, const StackFrame_141456aa0* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString_141456aa0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*DAT_142b57d10)();
const BSFixedString_141456aa0* FUN_1426ef030(const Variable_141456aa0* var);
void FUN_141b41d40(BSFixedString_141456aa0* dst, const char* src);
int FUN_142936bcc(void (*fn)());
bool FUN_141455cd0(Variable_141456aa0* self, void* callback, const BSFixedString_141456aa0* a0, const BSFixedString_141456aa0* a1, const BSFixedString_141456aa0* a2, const BSFixedString_141456aa0* a3, const BSFixedString_141456aa0* a4, void* vm, uint32_t stackId, Variable_141456aa0* outResult);
}

static inline const BSFixedString_141456aa0* UnpackString_141456aa0(const StackFrame_141456aa0& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return FUN_1426ef030(FUN_142704060(frame.parent, &frame, idx, baseIdx));
    }
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142b57d10));
    }
    return &DAT_1458d4170;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x141456aa0
bool NativeFunction_141456aa0::MarshallAndDispatch(
    Variable_141456aa0& self,
    void* vm,
    uint32_t stackId,
    Variable_141456aa0& outResult,
    const StackFrame_141456aa0& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.parent, &frame);
    const BSFixedString_141456aa0* a0 = UnpackString_141456aa0(frame, 0, baseIdx);
    const BSFixedString_141456aa0* a1 = UnpackString_141456aa0(frame, 1, baseIdx);
    const BSFixedString_141456aa0* a2 = UnpackString_141456aa0(frame, 2, baseIdx);
    const BSFixedString_141456aa0* a3 = UnpackString_141456aa0(frame, 3, baseIdx);
    const BSFixedString_141456aa0* a4 = UnpackString_141456aa0(frame, 4, baseIdx);
    return FUN_141455cd0(&self, this->callback, a0, a1, a2, a3, a4, vm, stackId, &outResult);
}
}   // namespace f4m_141456aa0

// @f4 0x141456d20
namespace f4m_141456d20 {
// A single word of lock-free state in the thread scrap allocator; the qualifier
// reflects that the word is shared with other threads.
typedef volatile int ScrapStateWord;

extern "C" {
extern int DAT_1438cce00;        // scrap-heap state flag
extern char DAT_1438cc980;       // thread scrap allocator anchor
extern char DAT_142db3e28;       // vtable of the impl class
void FUN_141b0f450(void*, void*);
void* FUN_141b0e470(void*);
void* FUN_141b13f70(void*, unsigned int, unsigned int);
}

struct CallableImpl {
    void* vtable;
    void* first;
    void* second;
};

// FUN_141456d20: clone the callable into fresh (or caller-provided) storage.  src: RTTI.
CallableImpl* FUN_141456d20(CallableImpl* self, void* storage)
{
    ScrapStateWord state = 0;
    if (!storage) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* allocator = FUN_141b0e470(&DAT_1438cc980);
        storage = FUN_141b13f70(allocator, 0x20, 8);
    }
    if (storage) {
        *(void**)storage = &DAT_142db3e28;
        CallableImpl* copy = (CallableImpl*)storage;
        copy->first = self->first;
        copy->second = self->second;
    }
    return (CallableImpl*)storage;
}
}   // namespace f4m_141456d20

// @f4 0x141456da0
namespace f4m_141456da0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db3de8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ac92e720bdcfda16adb3c5b4c31a2c2a>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ac92e720_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db3de8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141456da0

// @f4 0x141456e20
namespace f4m_141456e20 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_322960b9...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda322960b9FuncImpl
{
    virtual Lambda322960b9FuncImpl* _Copy(void* where) = 0;
    virtual Lambda322960b9FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda322960b9FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda322960b9FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141456e20

// @f4 0x141456e80
namespace f4m_141456e80 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ac92e720...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaac92e720FuncImpl
{
    virtual Lambdaac92e720FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaac92e720FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaac92e720FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaac92e720FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141456e80

// @f4 0x141456ee0
namespace f4m_141456ee0 {
// src: RTTI (std::_Func_impl of a lambda returning bool and taking BSScrapArray<BSScript::Variable>&); the captures
struct LambdaImpl_141456ee0 {
    void* vtable;     // 00
    void* capture0;   // 08
    void* capture1;   // 10
};

void FUN_1413dde40(void* a, void* arguments, void* b);

// src: RTTI (slot 2, _Do_call, of std::_Func_impl<lambda, ..., bool, BSScrapArray<BSScript::Variable>&>); runs the body, returns true.
bool FUN_141456ee0(LambdaImpl_141456ee0* impl, void* arguments)
{
    FUN_1413dde40(impl->capture0, arguments, impl->capture1);
    return true;
}
}   // namespace f4m_141456ee0

// @f4 0x141456f00
namespace f4m_141456f00 {
// src: RTTI (std::_Func_impl of a lambda returning bool and taking BSScrapArray<BSScript::Variable>&); the captures
struct LambdaImpl_141456f00 {
    void* vtable;     // 00
    void* capture0;   // 08
    void* capture1;   // 10
};

void FUN_1413dde40(void* a, void* arguments, void* b);

// src: RTTI (slot 2, _Do_call, of a second such std::_Func_impl); runs the body, returns true.
bool FUN_141456f00(LambdaImpl_141456f00* impl, void* arguments)
{
    FUN_1413dde40(impl->capture0, arguments, impl->capture1);
    return true;
}
}   // namespace f4m_141456f00

// @f4 0x141456f60
namespace f4m_141456f60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141456f60(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141456f60

// @f4 0x141456f70
namespace f4m_141456f70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141456f70(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141456f70

// @f4 0x141456f80
namespace f4m_141456f80 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db3e28;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_322960b94ee4fd4c4057c4420b7e75cf>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_322960b9_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db3e28;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141456f80

// src/f4staging/f4blk_141440000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"


// @f4 0x141440070
namespace f4m_141440070 {
struct Object_141440070 {
    void* unk00;                     
};

struct Item_141440070 {
    void* unk00;                     
    void* unk08;                     
};

struct Container_141440070 {
    void* unk00;                     
    uint8_t unk08[0x30];             
    uint32_t unk38;                  
};

struct Source_141440070 {
    uint8_t unk00[0x50];             
    void* unk50;                     
};

extern Object_141440070 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern char DAT_142b57d10;

void FUN_141b41d40(Object_141440070* self, const char* text);
uint32_t FUN_142704000(void* obj, Container_141440070* container);
Item_141440070* FUN_142704060(void* obj, Container_141440070* container, uint32_t which, uint32_t index);
Object_141440070* FUN_1426ef030(Item_141440070* item);
void FUN_142936bcc(void* obj);
uint32_t FUN_1404de1a0(Item_141440070* item);
void FUN_141435480(void* a, void* b, Object_141440070* name, bool flag, void* c, uint32_t d, void* e);

void FUN_141440070(Source_141440070* source, void* arg2, void* arg3, uint32_t arg4, void* arg5, Container_141440070* container)
{
    uint32_t index = FUN_142704000(container->unk00, container);

    Object_141440070* name;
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
        Item_141440070* item = FUN_142704060(container->unk00, container, 1, index);
        if (FUN_1404de1a0(item) == 5)
            flag = item->unk08 != 0;
        else
            flag = false;
    }
    else
        flag = false;

    FUN_141435480(arg2, source->unk50, name, flag, arg3, arg4, arg5);
}
}   // namespace f4m_141440070

// @f4 0x141440190
namespace f4m_141440190 {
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
}   // namespace f4m_141440190

// @f4 0x1414402b0
namespace f4m_1414402b0 {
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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* FUN_14139f590(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESObjectREFR* FUN_14139fdd0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1414372d0(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, BGSKeyword* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESObjectREFR* arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    BGSKeyword* arg2 = 1 < frame.size ? FUN_14139f590(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    return FUN_1414372d0(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1414402b0

// @f4 0x141440390
namespace f4m_141440390 {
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
TESObjectREFR* FUN_14139fdd0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1414373d0(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<TESObjectREFR, void, TESObjectREFR*, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESObjectREFR* arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    bool arg2 = 1 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 1, page)) : false;
    return FUN_1414373d0(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_141440390

// @f4 0x141440480
namespace f4m_141440480 {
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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t FUN_1404de1a0(const BSScript::Variable* var);
Actor* FUN_14139f290(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_141435e30(BSScript::Variable& baseValue, void* callback, Actor* arg1, unsigned int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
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
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    Actor* arg1 = 0 < frame.size ? FUN_14139f290(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    uint32_t arg2 = 1 < frame.size ? UnpackUInt(FUN_142704060(frame.parent, &frame, 1, page)) : 0u;
    return FUN_141435e30(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_141440480

// @f4 0x141440570
namespace f4m_141440570 {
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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t FUN_1404de1a0(const BSScript::Variable* var);
BGSKeyword* FUN_14139f590(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1414363a0(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<TESObjectREFR, void, BGSKeyword*, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BGSKeyword* arg1 = 0 < frame.size ? FUN_14139f590(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    bool arg2 = 1 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 1, page)) : false;
    return FUN_1414363a0(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_141440570

// @f4 0x141440660
namespace f4m_141440660 {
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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSLocation* FUN_1413a90c0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSLocationRefType* FUN_1413ade50(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_141436580(BSScript::Variable& baseValue, void* callback, BGSLocation* arg1, BGSLocationRefType* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BGSLocation* arg1 = 0 < frame.size ? FUN_1413a90c0(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    BGSLocationRefType* arg2 = 1 < frame.size ? FUN_1413ade50(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    return FUN_141436580(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_141440660

// @f4 0x141440740
namespace f4m_141440740 {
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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESForm* FUN_14139fc50(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSMod::Attachment::Mod* FUN_14143b310(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_141436b70(BSScript::Variable& baseValue, void* callback, TESForm* arg1, BGSMod::Attachment::Mod* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESForm* arg1 = 0 < frame.size ? FUN_14139fc50(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    BGSMod::Attachment::Mod* arg2 = 1 < frame.size ? FUN_14143b310(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    return FUN_141436b70(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_141440740

// @f4 0x141440820
namespace f4m_141440820 {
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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t FUN_1404de1a0(const BSScript::Variable* var);
const ActorValueInfo* FUN_14143b490(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1414375f0(BSScript::Variable& baseValue, void* callback, const ActorValueInfo* arg1, float arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<TESObjectREFR, void, const ActorValueInfo*, float>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    const ActorValueInfo* arg1 = 0 < frame.size ? FUN_14143b490(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    float arg2 = 1 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 1, page)) : 0.0f;
    return FUN_1414375f0(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_141440820

// @f4 0x141440910
namespace f4m_141440910 {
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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t FUN_1404de1a0(const BSScript::Variable* var);
const TESForm* FUN_14143b610(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_141437880(BSScript::Variable& baseValue, void* callback, const TESForm* arg1, unsigned int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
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
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    const TESForm* arg1 = 0 < frame.size ? FUN_14143b610(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    uint32_t arg2 = 1 < frame.size ? UnpackUInt(FUN_142704060(frame.parent, &frame, 1, page)) : 0u;
    return FUN_141437880(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_141440910

// @f4 0x141440a00
namespace f4m_141440a00 {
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
uint32_t FUN_1404de1a0(const TypeInfo* apVarType);

// BSScript::NativeFunction2<TESObjectREFR,void,bool,bool>::StubHandler<...>::CallStub  // src: PDB 1.10.155
bool FUN_141437c00(Variable* arSelf, const void* apStub, bool aArg1, bool aArg2, uint64_t arVM, uint32_t auiStackID, Variable* arRetVal);

// BSScript::Stack::GetPageForFrame  // src: PDB 1.10.155
uint32_t FUN_142704000(uint64_t aParent, const StackFrame* arStackFrame);

// BSScript::Stack::GetStackFrameVariable  // src: PDB 1.10.155
Variable* FUN_142704060(uint64_t aParent, const StackFrame* arStackFrame, uint32_t auiIndex, uint32_t auiPageHint);

// BSScript::NativeFunction2<TESObjectREFR,void,bool,bool>::MarshallAndDispatch  // src: PDB 1.10.155
bool FUN_141440a00(NativeFunction* pThis, Variable* arSelf, uint64_t arVM, uint32_t auiStackID, Variable* arRetVal, const StackFrame* arStackFrame)
{
    uint32_t uiPage = FUN_142704000(arStackFrame->rkParent, arStackFrame);

    Variable* firstArg;
    bool bArg1;
    if (arStackFrame->uiSize > 0
        && (firstArg = FUN_142704060(arStackFrame->rkParent, arStackFrame, 0, uiPage),
            FUN_1404de1a0(&firstArg->VarType) == 5))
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
        && (secondArg = FUN_142704060(arStackFrame->rkParent, arStackFrame, 1, uiPage),
            FUN_1404de1a0(&secondArg->VarType) == 5))
    {
        bArg2 = secondArg->uiValue != 0;
    }
    else
    {
        bArg2 = false;
    }

    return FUN_141437c00(arSelf, pThis->pStub, bArg1, bArg2, arVM, auiStackID, arRetVal);
}
}   // namespace f4m_141440a00

// @f4 0x141440b00
namespace f4m_141440b00 {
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

void FUN_141437ff0(void* caller, void* function, const BSFixedString* firstName,
                   const BSFixedString* secondName, void* argumentBlock,
                   unsigned int argumentCount, void* result);
}

void FUN_141440b00(NativeFunctionHandler* self, void* caller, void* argumentBlock,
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

    FUN_141437ff0(caller, self->function, firstName, secondName, argumentBlock, argumentCount,
                  result);
}
}   // namespace f4m_141440b00

// @f4 0x141440c40
namespace f4m_141440c40 {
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

    bool FUN_141440c40(ScriptVariable* self, VirtualMachine* vm, uint32_t stackId,
                       ScriptVariable* result, StackFrame* frame);
};

uint32_t FUN_142704000(Stack*, StackFrame*);
ScriptVariable* FUN_142704060(Stack*, StackFrame*, uint32_t argument, uint32_t page);
uint32_t FUN_1404de1a0(ScriptVariable*);
bool FUN_141438380(ScriptVariable* self, NativeCallback callback, int32_t count, bool enabled,
                   VirtualMachine* vm, uint32_t stackId, ScriptVariable* result);

inline int32_t ReadCountArgument(StackFrame* frame, uint32_t page)
{
    if (frame->argumentCount > 0) {
        ScriptVariable* value = FUN_142704060(frame->stack, frame, 0, page);
        if (FUN_1404de1a0(value) == 3)
            return value->integer < 0 ? 0 : value->integer;
    }
    return 0;
}

inline bool ReadEnabledArgument(StackFrame* frame, uint32_t page)
{
    if (frame->argumentCount > 1) {
        ScriptVariable* value = FUN_142704060(frame->stack, frame, 1, page);
        if (FUN_1404de1a0(value) == 5)
            return value->payload != 0;
    }
    return false;
}

bool NativeFunction::FUN_141440c40(ScriptVariable* self, VirtualMachine* vm, uint32_t stackId,
                                   ScriptVariable* result, StackFrame* frame)
{
    const uint32_t page = FUN_142704000(frame->stack, frame);
    int32_t count;
    if (frame->argumentCount > 0) {
        ScriptVariable* value = FUN_142704060(frame->stack, frame, 0, page);
        if (FUN_1404de1a0(value) == 3) {
            count = value->integer < 0 ? 0 : value->integer;
        } else {
            count = 0;
        }
    } else {
        count = 0;
    }
    bool enabled = ReadEnabledArgument(frame, page);
    return FUN_141438380(self, callback, count, enabled, vm, stackId, result);
}
}   // namespace f4m_141440c40

// @f4 0x141440d40
namespace f4m_141440d40 {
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
TESObjectREFR* FUN_14139fdd0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1414398b0(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<TESObjectREFR, bool, TESObjectREFR*, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESObjectREFR* arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    bool arg2 = 1 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 1, page)) : false;
    return FUN_1414398b0(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_141440d40

// @f4 0x141440e30
namespace f4m_141440e30 {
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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t FUN_1404de1a0(const BSScript::Variable* var);
TESForm* FUN_14139fc50(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1414392e0(BSScript::Variable& baseValue, void* callback, TESForm* arg1, unsigned int arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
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
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESForm* arg1 = 0 < frame.size ? FUN_14139fc50(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    uint32_t arg2 = 1 < frame.size ? UnpackUInt(FUN_142704060(frame.parent, &frame, 1, page)) : 0u;
    return FUN_1414392e0(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_141440e30

// @f4 0x141440f20
namespace f4m_141440f20 {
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
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
TESForm* FUN_14139fc50(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSMod::Attachment::Mod* FUN_14143b310(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1414394a0(BSScript::Variable& baseValue, void* callback, TESForm* arg1, BGSMod::Attachment::Mod* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESForm* arg1 = 0 < frame.size ? FUN_14139fc50(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    BGSMod::Attachment::Mod* arg2 = 1 < frame.size ? FUN_14143b310(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    return FUN_1414394a0(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_141440f20

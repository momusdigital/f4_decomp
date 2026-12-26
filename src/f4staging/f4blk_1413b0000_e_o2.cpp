// src/f4staging/f4blk_1413b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include <cstdlib>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1413be040
namespace f4m_1413be040 {
class TESObjectREFR;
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
bool FUN_1413bd790(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_1413bd790(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413be040

// @f4 0x1413be0e0
namespace f4m_1413be0e0 {
class TESQuest;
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
TESQuest* FUN_1413bdb10(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_1413bd840(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, TESQuest*>::Callback callback, TESQuest* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_1413bdb10(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_1413bd840(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, TESQuest*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413be0e0

// @f4 0x1413be180
namespace f4m_1413be180 {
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

inline bool UnpackBool(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 5 ? variable->value.raw != 0 : false;
}

bool FUN_1413bd8f0(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_1413bd8f0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413be180

// @f4 0x1413be230
namespace f4m_1413be230 {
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
uint64_t FUN_1413bd9a0(void* first, void* handler, void* name, void* second, int32_t flag, void* last);

uint64_t FUN_1413be230(NativeFunctionOwner* owner, void* first, void* second, int32_t flag, void* last, ArgumentBlock* block)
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
    return FUN_1413bd9a0(first, owner->handler, name, second, flag, last);
}
}   // namespace f4m_1413be230

// @f4 0x1413be300
namespace f4m_1413be300 {
struct Record_1413be300 {
    void* manager;                 
    uint8_t unk08[0x30];           
    uint32_t count;                
};

struct Item_1413be300 {
    uint64_t unk00;                
    int32_t value;                 
};

struct Context_1413be300 {
    uint8_t unk00[0x50];           
    void* unk50;                   
};

struct Object_1413be300 {
    void* data;                    
};

extern "C" uint32_t DAT_1458d4178;
extern "C" Object_1413be300 DAT_1458d4170;
extern "C" const char DAT_142c4bb83[];
extern "C" uint8_t DAT_142b57d10;

uint32_t FUN_142704000(void* manager, Record_1413be300* record);
void* FUN_142704060(void* manager, Record_1413be300* record, int kind, uint32_t index);
void* FUN_1426ef030(void* item);
void FUN_142936bcc(uint8_t*);
int FUN_1404de1a0(void*);
uint32_t FUN_1413bd580(void* target, void* field, Object_1413be300* name, int32_t value, void* arg3, uint32_t arg4, void* arg5);
void FUN_141b41d40(Object_1413be300* str, const char* text);

uint32_t FUN_1413be300(Context_1413be300* context, void* target, void* arg3, uint32_t arg4, void* arg5, Record_1413be300* record)
{
    uint32_t index = FUN_142704000(record->manager, record);

    Object_1413be300* name;
    if (record->count > 0) {
        void* item = FUN_142704060(record->manager, record, 0, index);
        name = (Object_1413be300*)FUN_1426ef030(item);
    } else {
        name = &DAT_1458d4170;
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(name, DAT_142c4bb83);
            FUN_142936bcc((uint8_t*)&DAT_142b57d10);
        }
    }

    int32_t value;
    if (record->count > 1) {
        Item_1413be300* item = (Item_1413be300*)FUN_142704060(record->manager, record, 1, index);
        if (FUN_1404de1a0((void*)item) == 3) {
            int32_t raw = item->value;
            value = raw < 0 ? 0 : raw;
        } else {
            value = 0;
        }
    } else {
        value = 0;
    }

    return FUN_1413bd580(target, context->unk50, name, value, arg3, arg4, arg5);
}
}   // namespace f4m_1413be300

// @f4 0x1413be420
namespace f4m_1413be420 {
extern unsigned int FUN_142704000(void* context, void* arguments);
extern void* FUN_142704060(void* context, void* arguments, unsigned int index, unsigned int type);
extern void* FUN_1426ef030(void* argument);
extern void** FUN_1426ef0f0(void* argument);
extern unsigned int DAT_1458d4178;
extern void* DAT_1458d4170;
extern const char DAT_142c4bb83[];
extern void FUN_141b41d40(void* string, const char* text);
extern void FUN_142b57d10();
extern int FUN_142936bcc(void (*callback)());
extern bool FUN_1413bd630(void* target, void* owner, void* name, void* object, void* context, unsigned int flags, void* result);
// src: reasoned name; unwraps optional string and object arguments for a native call.
bool InvokeNativeWithOptionalNameAndObject(void* self, void* target, void* context,
    unsigned int flags, void* result, void* arguments)
{
    char* values = static_cast<char*>(arguments);
    unsigned int type = FUN_142704000(*static_cast<void**>(arguments), arguments);
    void* name;
    if (*reinterpret_cast<unsigned int*>(values + 0x38) > 0) {
        void* argument = FUN_142704060(*static_cast<void**>(arguments), arguments, 0, type);
        name = FUN_1426ef030(argument);
    } else {
        name = &DAT_1458d4170;
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
            FUN_142936bcc(FUN_142b57d10);
        }
    }
    void* object;
    if (*reinterpret_cast<unsigned int*>(values + 0x38) > 1) {
        void* argument = FUN_142704060(*static_cast<void**>(arguments), arguments, 1, type);
        object = *FUN_1426ef0f0(argument);
    } else {
        object = 0;
    }
    return FUN_1413bd630(target, *reinterpret_cast<void**>(static_cast<char*>(self) + 0x50),
        name, object, context, flags, result);
}
}   // namespace f4m_1413be420

// @f4 0x1413be530
namespace f4m_1413be530 {
struct BSFixedString_1413be530 { const char* data; };

struct Variable_1413be530 {
    uint64_t type;
    union {
        int32_t intVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_1413be530 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction_1413be530 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_1413be530& self,
        void* vm,
        uint32_t stackId,
        Variable_1413be530& outResult,
        const StackFrame_1413be530& frame) const;
};

extern "C" {
uint32_t FUN_142704000(void* parent, const StackFrame_1413be530* frame);
const Variable_1413be530* FUN_142704060(void* parent, const StackFrame_1413be530* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString_1413be530 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*DAT_142b57d10)();
const BSFixedString_1413be530* FUN_1426ef030(const Variable_1413be530* var);
void FUN_141b41d40(BSFixedString_1413be530* dst, const char* src);
int FUN_142936bcc(void (*fn)());
uint32_t FUN_1404de1a0(const Variable_1413be530* var);
bool FUN_1413bda40(Variable_1413be530* self, void* callback, const BSFixedString_1413be530* a0, const BSFixedString_1413be530* a1, uint32_t a2, void* vm, uint32_t stackId, Variable_1413be530* outResult);
}

static inline const BSFixedString_1413be530* UnpackString_1413be530(const StackFrame_1413be530& frame, uint32_t idx, uint32_t baseIdx) {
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

static inline uint32_t UnpackUInt_1413be530(const StackFrame_1413be530& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        const Variable_1413be530* v = FUN_142704060(frame.parent, &frame, idx, baseIdx);
        if (FUN_1404de1a0(v) == 3) {
            int32_t raw = v->intVal;
            return raw < 0 ? 0 : static_cast<uint32_t>(raw);
        }
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413be530
bool NativeFunction_1413be530::MarshallAndDispatch(
    Variable_1413be530& self,
    void* vm,
    uint32_t stackId,
    Variable_1413be530& outResult,
    const StackFrame_1413be530& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.parent, &frame);
    const BSFixedString_1413be530* a0 = UnpackString_1413be530(frame, 0, baseIdx);
    const BSFixedString_1413be530* a1 = UnpackString_1413be530(frame, 1, baseIdx);
    uint32_t a2 = UnpackUInt_1413be530(frame, 2, baseIdx);
    return FUN_1413bda40(&self, this->callback, a0, a1, a2, vm, stackId, &outResult);
}
}   // namespace f4m_1413be530

// @f4 0x1413bea10
namespace f4m_1413bea10 {
extern long DAT_145ade540;
extern unsigned int DAT_145ade570;
extern const void* DAT_142d9be88;
void FUN_142bf9480();

class BSPrecisionTimer
{
public:
    static void Initialize() throw();
};

namespace GameScript
{
namespace
{
    class LatentPlayerMover : public BSPrecisionTimer
    {
    public:
        LatentPlayerMover()
            : m_vftable(&DAT_142d9be88)
            , m_pUnk08(0)
            , m_pUnk10(0)
            , m_pUnk18(0)
            , m_iUnk20(0)
            , m_bUnk24(false)
        {
            Initialize();
        }

    private:
        const void* m_vftable;  // 0x00
        void* m_pUnk08;         // 0x08
        void* m_pUnk10;         // 0x10
        void* m_pUnk18;         // 0x18
        int m_iUnk20;           // 0x20
        bool m_bUnk24;          // 0x24
    };
}
}

extern GameScript::LatentPlayerMover DAT_145ade548;

// src: PC_PDB_2019 0x1413bea10
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance()
    {
        long& initBarrier = DAT_145ade540;

        long state = initBarrier;
        if (state != 2)
        {
            state = _InterlockedCompareExchange(&initBarrier, 1, 0);
            if (state == 1)
            {
                unsigned int spin = 0;
                for (;;)
                {
                    if (spin < 10000)
                    {
                        ++spin;
                        Sleep(0);
                    }
                    else
                        Sleep(1);
                    const long newState = initBarrier;
                    state = newState;
                    if (newState != 1)
                        break;
                }
            }
        }

        if ((DAT_145ade570 & 1) == 0)
        {
            DAT_145ade570 |= 1;
            new (&DAT_145ade548) T();
            atexit(FUN_142bf9480);
        }

        if (state == 0)
        {
            _mm_mfence();
            initBarrier = 2;
        }
        return DAT_145ade548;
    }
};

template class BSTSingletonImplicit<GameScript::LatentPlayerMover>;
}   // namespace f4m_1413bea10

// @f4 0x1413beb00
namespace f4m_1413beb00 {
struct RefCountedEntry_1413beb00
{
	void** vtable;
	long refCount;
};

struct ObjectTypeInfo_1413beb00;

struct SmartPointer_1413beb00
{
	RefCountedEntry_1413beb00* ptr;
};

struct TypeInfo_1413beb00
{
	uint64_t data;
};

struct VirtualMachineVTable_1413beb00
{
	void (*pad00[8])();
	bool (*GetObjectTypeInfo)(void* vm, void* type, SmartPointer_1413beb00* out);
};

struct VirtualMachine_1413beb00
{
	VirtualMachineVTable_1413beb00* vtable;
};

extern uint8_t DAT_145ade4e8;

extern "C" TypeInfo_1413beb00* FUN_1426fcb40(TypeInfo_1413beb00* out, SmartPointer_1413beb00* ptr, bool flag);

TypeInfo_1413beb00* FUN_1413beb00(TypeInfo_1413beb00* out, VirtualMachine_1413beb00* vm)
{
	SmartPointer_1413beb00 pobjType;
	pobjType.ptr = nullptr;
	TypeInfo_1413beb00 converted;
	TypeInfo_1413beb00 constant;
	TypeInfo_1413beb00* value;

	if (vm->vtable->GetObjectTypeInfo(vm, &DAT_145ade4e8, &pobjType))
		value = FUN_1426fcb40(&converted, &pobjType, false);
	else
	{
		constant.data = 0;
		*reinterpret_cast<uint32_t*>(&constant) = 1;
		value = &constant;
	}

	*reinterpret_cast<uint64_t*>(out) = *reinterpret_cast<uint64_t*>(value);

	RefCountedEntry_1413beb00* held = pobjType.ptr;
	if (held != nullptr && _InterlockedDecrement(&held->refCount) == 0)
		reinterpret_cast<void (*)(RefCountedEntry_1413beb00*, int)>(held->vtable[0])(held, 1);

	return out;
}
}   // namespace f4m_1413beb00

// @f4 0x1413bec80
namespace f4m_1413bec80 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413bec80_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413bec80_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413bec80(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x50, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413bec80

// @f4 0x1413bed90
namespace f4m_1413bed90 {
// src: STRING "MagicEffect" (the script object type name it passes); reasoned name. It forwards the type id 0x15 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413bed90(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x15, "MagicEffect");
}
}   // namespace f4m_1413bed90

// @f4 0x1413beee0
namespace f4m_1413beee0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413beee0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413beee0

// @f4 0x1413bef60
namespace f4m_1413bef60 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413bef60(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413bef60

// @f4 0x1413beff0
namespace f4m_1413beff0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413beff0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413beff0

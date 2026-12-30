// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include "shared/ASStringNode.h"
#include "shared/AllocInfo.h"
#include "shared/FirstBase.h"
#include "shared/SecondBase.h"
#include "shared/TableType.h"
#include "shared/WeakProxy.h"
#include "shared/MemoryHeap.h"

// @f4 0x1420edc40  Scaleform/gfx/as3/as3_tracer.cpp:1255
namespace ns_Scaleform_GFx_AS3_TR_State_exec_subtract_i {
struct State;
struct Tracer;
struct CallFrame;
struct VMAbcFile;
struct VM;
struct int_;

struct State
{
	Tracer* p0;
    void exec_subtract_i();
};

struct Tracer
{
	char pad00[0x20];
	CallFrame* p20;
};

struct CallFrame
{
	char pad00[0x28];
	VMAbcFile* p28;
};

struct VMAbcFile
{
	char pad00[0x28];
	VM* p28;
};

struct VM
{
	char pad00[0x200];
	int_* p200;
};

struct int_
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(State*, unsigned int, unsigned __int64, unsigned int);

void State::exec_subtract_i()
{
	Scaleform_GFx_AS3_TR_State_RefineOpCodeStack2(this, 0xc6, p0->p20->p28->p28->p200->uc8, 0x7a);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_subtract_i

// @f4 0x1420edc70  Scaleform/gfx/as3/as3_codeexecute.cpp:1726
namespace ns_Scaleform_GFx_AS3_VM_exec_subtract_i {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" long Scaleform_GFx_AS3_ToType_long_tmp;

namespace Scaleform {

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    Scaleform_Memory_pGlobalHeap->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.VS._1 = 0;
                value.VS._2 = 0;
            }
            else
                ReleaseInternal();
        }
    }

    CheckResult Convert2Int32(long& result) const;
    __declspec(noalias) void SetSInt32(long number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        long VInt;
        struct { void* _1; void* _2; } VS;
    } value;
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    Value& Top1() { return pCurrent[-1]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_subtract_i();

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
};

enum ConversionStatus
{
    ConversionFailed,
    ConversionSucceeded
};

inline bool IsConversionSuccessful(ConversionStatus status)
{
    return static_cast<unsigned char>(status) != 0;
}

inline ConversionStatus ConvertRightOperand(Value& right)
{
    long converted;
    if (right.Convert2Int32(converted))
    {
        right.SetSInt32(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

inline ConversionStatus ConvertLeftOperand(Value& left, ConversionStatus passed)
{
    long converted;
    if (!IsConversionSuccessful(passed) || !left.Convert2Int32(converted))
        return ConversionFailed;
    left.SetSInt32(converted);
    return ConversionSucceeded;
}

struct OperandView
{
    long& Reference;
    const bool Passed;
    OperandView(long& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    long& Get() const { return Reference; }
};

inline OperandView SelectOperand(long& normal, long& fallback, bool flag)
{
    const OperandView operand(normal, flag);
    if (operand.Succeeded())
        return OperandView(operand.Get(), flag);
    return OperandView(fallback, flag);
}

// src: PC_PDB_2019 0x1420edc70
void VM::exec_subtract_i()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertRightOperand(right);
    const long subtrahend =
        SelectOperand(right.value.VInt, Scaleform_GFx_AS3_ToType_long_tmp, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertLeftOperand(left, passed);
    long* operand = &Scaleform_GFx_AS3_ToType_long_tmp;
    if (IsConversionSuccessful(passed))
        operand = &left.value.VInt;
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        *operand -= subtrahend;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_subtract_i

// @f4 0x1420eddc0  Scaleform/gfx/as3/as3_tracer.cpp:2316
namespace ns_Scaleform_GFx_AS3_TR_State_exec_swap {
struct State;

struct State
{
	unsigned __int64 u0;
    void exec_swap(bool auiArg1);
};

void Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(unsigned __int64, unsigned int);
void Scaleform_GFx_AS3_TR_State_SwapOp(State*);

void State::exec_swap(bool simulate)
{
	if (!(unsigned char)simulate)
	{
	Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(u0, 0x2b);
	}
	Scaleform_GFx_AS3_TR_State_SwapOp(this);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_swap

// @f4 0x1420eddf0  Scaleform/gfx/as3/as3_codeexecute.cpp:810
namespace ns_Scaleform_GFx_AS3_VM_exec_swap {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value {
    unsigned int Flags;
    struct Extra { void* pWeakProxy; } Bonus;
    struct Payload {
        uintptr_t first, second;
    } value;
public:
    enum PickType { PickValue };
    Value(Value& other, PickType) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.Flags = 0;
    }

    void PickUnsafe(Value& other);
};

template<class T>
inline void PrefetchObj(const T* object) {
    for (size_t offset = 0; offset < sizeof(T); offset += 32)
        _mm_prefetch(reinterpret_cast<const char*>(object) + offset, _MM_HINT_T1);
}

inline void Value::PickUnsafe(Value& other) {
    PrefetchObj(&other);
    memcpy(this, &other, sizeof(Value));
    other.Flags = 0;
}

class VSBase {
    Value* pCurrent;
    Value* pStack;
    Value& Top0() const { return *pCurrent; }
    Value& Top1() const { return pCurrent[-1]; }
public:
    void SwapTop();
};

inline void VSBase::SwapTop() {
    Value saved(Top0(), Value::PickValue);
    Top0().PickUnsafe(Top1());
    Top1().PickUnsafe(saved);
}

class ValueStack : public VSBase {
    void* pCurrentPage;
    void* pReservedPage;
};

class VM {
public:
    virtual ~VM();
    void exec_swap();
private:
    bool Initialized, InDestructor, LoadingAbcFile;
    void* StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    ValueStack OpStack;
};

// src: PC_PDB_2019 0x1420eddf0
void VM::exec_swap() {
    OpStack.SwapTop();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_swap

// @f4 0x1420ede60  Scaleform/gfx/as3/as3_tracer.cpp:3367
namespace ns_Scaleform_GFx_AS3_TR_State_exec_switch {
// src: reasoned names from the record initialization and offset calculations
struct Value {
    Value() : kind(0), target(0) {}

    uint32_t kind;
    void* target;
    uint64_t offset;
    uint64_t length;
};

struct FixupRecords {
    void PopBack(void* allocator);

    Value* data;
    size_t size;
    size_t capacity;
};

struct OffsetLookup;
struct FixupTarget;
struct State;

struct Tracer {
    uint64_t position;
    uint64_t start;
    uint64_t limit;
    void* output;
    void* allocator;
    void* labels;
    uint64_t baseOffset;
    uint64_t endOffset;
    void* relocations;
    OffsetLookup* offsets;
};

struct State {
    Tracer* writer;
    void* parent;
    uint64_t startOffset;
    uint64_t endOffset;
    void* labels;
    void* targets;
    void* allocator;
    FixupRecords records;
    void* recordAllocator;
};

struct FixupTarget {
    uint64_t offset;
};

void Scaleform_GFx_AS3_Tracer_AddBlock(Tracer* writer, State* table, uint64_t offset, int kind, bool relative);
void Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(Tracer* writer, int kind);
void Scaleform_GFx_AS3_Tracer_PushNewOpCodeArg0(Tracer* writer, int64_t index);
void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(FixupRecords* records, void* allocator, size_t size);
void Scaleform_GFx_AS3_Tracer_StoreOffset(Tracer* writer, uint64_t offset, State* table, uint32_t displacement,
                   int slot);
uint32_t Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_uint64(OffsetLookup* offsets, FixupTarget* target);
int Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(OffsetLookup* offsets, FixupTarget* target);

inline void FixupRecords::PopBack(void* allocator) {
    size_t oldSize = size;
    size_t newSize = oldSize - 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(this, allocator, newSize);
    if (newSize > oldSize) {
        Value* record = data + oldSize;
        size_t count = newSize - oldSize;
        while (count != 0) {
            new (record) Value;
            ++record;
            --count;
        }
    }
}

// src: reasoned name from the lookup switch opcode and case operands
void EmitLookupSwitch(State* table, FixupTarget* bcp) {
    Tracer* writer = table->writer;
    Scaleform_GFx_AS3_Tracer_PushNewOpCode_AS3_All(writer, 27);

    table->records.PopBack(table->recordAllocator);

    uint64_t baseOffset = writer->baseOffset;
    uint32_t offset = Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_uint64(writer->offsets, bcp);
    Scaleform_GFx_AS3_Tracer_StoreOffset(writer, bcp->offset, table,
                   static_cast<uint32_t>(baseOffset) - static_cast<uint32_t>(bcp->offset) + offset,
                   1);

    int lastIndex = Scaleform_GFx_AS3_Abc_ReadU30_unsigned_char_uint64(writer->offsets, bcp);
    Scaleform_GFx_AS3_Tracer_PushNewOpCodeArg0(writer, lastIndex);
    for (int index = 0; index <= lastIndex; ++index) {
        offset = Scaleform_GFx_AS3_Abc_ReadS24_unsigned_char_uint64(writer->offsets, bcp);
        Scaleform_GFx_AS3_Tracer_StoreOffset(writer, bcp->offset, table,
                       static_cast<uint32_t>(baseOffset) - static_cast<uint32_t>(bcp->offset) +
                           offset,
                       index + 3);
    }
    Scaleform_GFx_AS3_Tracer_AddBlock(writer, table, bcp->offset, 1, true);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_switch

// @f4 0x1420edf90  Scaleform/gfx/as3/as3_tracer.cpp:394
namespace ns_Scaleform_GFx_AS3_TR_State_exec_sxi16 {
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_sxi16(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_sxi16

// @f4 0x1420edff0  Scaleform/gfx/as3/as3_tracer.cpp:378
namespace ns_Scaleform_GFx_AS3_TR_State_exec_sxi1 {
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_sxi1(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_sxi1

// @f4 0x1420ee050  Scaleform/gfx/as3/as3_tracer.cpp:386
namespace ns_Scaleform_GFx_AS3_TR_State_exec_sxi8 {
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct ASString
{
    ASStringNode* pNode;

    void Release()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
};

struct NamedValue
{
    void* pOwner;
    ASString Name;
};

struct VM;

struct Traits
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    VM* pVM;
};

struct ClassInfo
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* pTraits;
};

struct Object
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ClassInfo* pClass;
};

extern char Scaleform_GFx_AS3_fl_VerifyErrorTI;

NamedValue* Scaleform_GFx_AS3_VM_Error_ctor(NamedValue* result, unsigned int id, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowErrorInternal(VM* vm, const NamedValue* value, void* info);

void Scaleform_GFx_AS3_TR_State_exec_sxi8(Object** self)
{
    VM* vm = (*self)->pClass->pTraits->pVM;
    NamedValue value;
    Scaleform_GFx_AS3_VM_ThrowErrorInternal(vm, Scaleform_GFx_AS3_VM_Error_ctor(&value, 0x3e9, vm), &Scaleform_GFx_AS3_fl_VerifyErrorTI);
    value.Name.Release();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_sxi8

// @f4 0x1420ee0b0  Scaleform/gfx/as3/as3_tracer.cpp:2465
namespace ns_Scaleform_GFx_AS3_TR_State_exec_throw {
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

template <class T>
struct ConstructorMov {
    static void Construct(void* p, const T& source);
    static void ConstructArray(void* p, UPInt count)
    {
        T* pdata = static_cast<T*>(p);
        for (UPInt i = 0; i < count; ++i, ++pdata)
            ::new (pdata) T();
    }
};

// src: Scaleform SDK (class shape): the dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ConstructorMov<T>::Construct(&this->Data[this->Size - 1], val);
    }

    T& Back() { return this->Data[this->Size - 1]; }

    __forceinline void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            ConstructorMov<T>::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    __forceinline void PopBack() { Resize(this->Size - 1); }

    const void* pHeap;  // 18
};

namespace GFx {
namespace AS3 {

    class Value {
    public:
        Value() : Flags(0), Bonus(nullptr) {}

        unsigned int Flags;  // 00
        void* Bonus;         // 08
        void* p0;            // 10
        void* p1;            // 18
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_throw = 0x03 };
        }
    }

    namespace TR {
        class State;
    }

    // src: PC_PDB_2019 (class and member names)
    class Tracer {
    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op);
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_throw(UPInt bcp);

            Value& GetRegister(unsigned long ind) { return Registers[ind]; }

            void PushOp(const Value& v) { OpStack.PushBack(v); }

            Tracer* pTracer;                 // 00
            char pad08[0x18 - 0x08];
            Value* Registers;                // 18
            char pad20[0x38 - 0x20];
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> OpStack;     // 38
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> ScopeStack;  // 58
        };

    }  // namespace TR
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420ee0b0
void TR::State::exec_throw(Scaleform::UPInt bcp)
{
    (void)bcp;
    pTracer->PushNewOpCode(Abc::Code::op_throw);
    OpStack.PopBack();
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_throw

// @f4 0x1420ee130  Scaleform/gfx/as3/as3_codeexecute.cpp:113
namespace ns_Scaleform_GFx_AS3_VM_exec_throw {

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Value
{
    uint32_t flags;
    uint32_t unk04;
    WeakProxy* weakProxy;
    void* data;
    void* data2;

    int GetKind() const { return flags & 0x1f; }
    bool IsWeakRef() const { return (flags >> 9) & 1; }
    void ReleaseInternal();

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
            {
                WeakProxy* proxy = weakProxy;
                if (--proxy->refCount == 0)
                    Scaleform_Memory_pGlobalHeap->Free(proxy);
                weakProxy = 0;
                flags &= ~0x21fu;
                data = 0;
                data2 = 0;
            }
            else
            {
                ReleaseInternal();
            }
        }
    }
};

struct ValueStack
{
    Value* top;
};

struct Slot
{
    void* value;
};

struct SlotTable
{
    Slot* entries;
};

struct CallFrame
{
    uint8_t unk00[0x28];
    void* pFile;
};

SlotTable* Scaleform_GFx_AS3_VMAbcFile_GetOpCode(void* owner, CallFrame* traits);

struct VM
{
    uint8_t unk00[0x40];
    ValueStack opStack;
    uint8_t unk48[0x68];
    Value result;

    void PickTop(Value& target)
    {
        const Value* top = opStack.top;
        target.flags = top->flags;
        target.weakProxy = top->weakProxy;
        target.data = top->data;
        target.data2 = top->data2;
        --opStack.top;
    }

    void Scaleform_GFx_AS3_VM_OnException(size_t index, CallFrame* traits);
    void Scaleform_GFx_AS3_VM_exec_throw(Slot* slot, CallFrame* traits);
};

void VM::Scaleform_GFx_AS3_VM_exec_throw(Slot* cp, CallFrame* cf)
{
    result.Release();
    PickTop(result);
    size_t index = cp - Scaleform_GFx_AS3_VMAbcFile_GetOpCode(cf->pFile, cf)->entries;
    Scaleform_GFx_AS3_VM_OnException(index, cf);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_throw

// @f4 0x1420ee380  Scaleform/gfx/as3/as3_codeexecute.cpp:1434
namespace ns_Scaleform_GFx_AS3_VM_exec_urshift {
namespace Scaleform {
struct MemoryHeap;
}

extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" unsigned long Scaleform_GFx_AS3_ToType_unsigned_long_tmp;

namespace Scaleform {

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Free(void* memory);
};

namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool succeeded) : Result(succeeded) {}
    ~CheckResult() {}
    operator bool() const { return Result; }

private:
    bool Result;
};

struct WeakProxy
{
    int RefCount;
};

class Value
{
public:
    __forceinline ~Value() { Release(); }

    __forceinline void Release()
    {
        const unsigned int flags = Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            const bool weak = ((flags >> 9) & 1) != 0;
            if (weak)
            {
                WeakProxy* proxy = pWeakProxy;
                if (--proxy->RefCount == 0)
                    Scaleform_Memory_pGlobalHeap->Free(proxy);
                Flags &= 0xfffffde0;
                pWeakProxy = 0;
                value.VS._1 = 0;
                value.VS._2 = 0;
            }
            else
                ReleaseInternal();
        }
    }

    CheckResult Convert2UInt32(unsigned long& result) const;
    __declspec(noalias) void SetUInt32(unsigned long number);

private:
    __declspec(noalias) void ReleaseInternal();

public:
    unsigned int Flags;
    WeakProxy* pWeakProxy;
    union
    {
        unsigned long VUInt;
        struct { void* _1; void* _2; } VS;
    } value;
};

struct ValueStack
{
    Value* pCurrent;

    Value& Top0() { return pCurrent[0]; }
    Value& Top1() { return pCurrent[-1]; }
    __forceinline void PopBack()
    {
        pCurrent->~Value();
        --pCurrent;
    }
};

class VM
{
public:
    void exec_urshift();

    void* vtable;
    unsigned char vmState[0x38];
    ValueStack OpStack;
};

enum ConversionStatus
{
    ConversionFailed,
    ConversionSucceeded
};

inline bool IsConversionSuccessful(ConversionStatus status)
{
    return static_cast<unsigned char>(status) != 0;
}

inline ConversionStatus ConvertShiftCount(Value& right)
{
    unsigned long converted;
    if (right.Convert2UInt32(converted))
    {
        right.SetUInt32(converted);
        return ConversionSucceeded;
    }
    return ConversionFailed;
}

inline ConversionStatus ConvertLeftOperand(Value& left, ConversionStatus passed)
{
    unsigned long converted;
    if (!IsConversionSuccessful(passed) || !left.Convert2UInt32(converted))
        return ConversionFailed;
    left.SetUInt32(converted);
    return ConversionSucceeded;
}

struct OperandView
{
    unsigned long& Reference;
    const bool Passed;
    OperandView(unsigned long& value, bool flag) : Reference(value), Passed(flag) {}

    bool Succeeded() const { return Passed; }
    unsigned long& Get() const { return Reference; }
};

inline OperandView SelectOperand(unsigned long& normal, unsigned long& fallback, bool flag)
{
    const OperandView operand(normal, flag);
    if (operand.Succeeded())
        return OperandView(operand.Get(), flag);
    return OperandView(fallback, flag);
}

// src: PC_PDB_2019 0x1420ee380
void VM::exec_urshift()
{
    Value& right = OpStack.Top0();
    ConversionStatus passed = ConvertShiftCount(right);
    const unsigned long shift =
        SelectOperand(right.value.VUInt, Scaleform_GFx_AS3_ToType_unsigned_long_tmp, IsConversionSuccessful(passed)).Get();
    Value& left = OpStack.Top1();
    passed = ConvertLeftOperand(left, passed);
    unsigned long* operand = &Scaleform_GFx_AS3_ToType_unsigned_long_tmp;
    if (IsConversionSuccessful(passed))
        operand = &left.value.VUInt;
    OpStack.PopBack();
    if (IsConversionSuccessful(passed))
        *operand >>= shift & 0x1f;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_urshift

// @f4 0x1420ee4c0  Scaleform/gfx/as3/as3_movieroot.cpp:2613
namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionQueueIterator_getNext {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace MovieRoot {

// The action entry is the node stored in an action queue; only the link is touched here.  src: PC_PDB_2019
struct ActionEntry {
    ActionEntry* pNextEntry;
    unsigned char reserved[96];
};

// Per-level chain bookkeeping: the head, the tail, and the root sentinel.  src: PC_PDB_2019
struct ActionLevel {
    ActionEntry* pFirst;
    ActionEntry* pLast;
    ActionEntry* pRoot;
};

// ActionQueueType holds seven level chains followed by the queue's modification counter.  src: PC_PDB_2019
struct ActionQueueType {
    ActionLevel Levels[7];
    int ModId;

    void AddToFreeList(ActionEntry* entry);
};

// src: PC_PDB_2019
struct ActionQueueIterator {
    int ModId;
    ActionQueueType* pActionQueue;
    ActionEntry* pCurEntry;
    ActionEntry* pRootEntry;
    ActionEntry* pLastEntry;
    int Level;

    ActionEntry const* getNext();
};

ActionEntry const* ActionQueueIterator::getNext() // src: PC_PDB_2019 0x1420ee4c0
{
    if (pActionQueue->ModId != ModId) {
        ModId = pActionQueue->ModId;
        pCurEntry = pRootEntry ? pRootEntry->pNextEntry : pActionQueue->Levels[Level].pFirst;
    }

    ActionEntry* cur = pCurEntry;
    if (cur) {
        if (cur == pActionQueue->Levels[Level].pLast) {
            ActionEntry* next = cur->pNextEntry;
            pActionQueue->Levels[Level].pLast = next ? next : pRootEntry;
        }
        if (pCurEntry == pActionQueue->Levels[Level].pFirst)
            pActionQueue->Levels[Level].pFirst = pCurEntry->pNextEntry;
        else if (pRootEntry)
            pRootEntry->pNextEntry = pCurEntry->pNextEntry;
        pCurEntry = pCurEntry->pNextEntry;
    }

    if (pActionQueue->Levels[Level].pFirst == 0) {
        pActionQueue->Levels[Level].pLast = 0;
        pActionQueue->Levels[Level].pRoot = 0;
    }

    if (pLastEntry) {
        pLastEntry->pNextEntry = 0;
        pActionQueue->AddToFreeList(pLastEntry);
        ++pActionQueue->ModId;
        ModId = pActionQueue->ModId;
    }
    pLastEntry = cur;
    return cur;
}

} // namespace MovieRoot
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionQueueIterator_getNext

// @f4 0x1420ee610  Scaleform/gfx/as3/as3_object.cpp:2089
void Scaleform_GFx_AS3_Class_lengthGet(void*, unsigned* result)
{
    *result = 1;
}

// @f4 0x1420ee620  Scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.h:319
extern int v_AS3_All;
extern int S9_AS3_All;
extern void* v_Bonus_pWeakProxy_AS3_All;
void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_lengthSet_Value(void*, void*, int);
void atexit_atonexit(void (*)(), int);
void atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_lengthSet_AS3_All(void* apArg1, int apArg2)
{
    if ((S9_AS3_All & 1) == 0)
    {
        S9_AS3_All = S9_AS3_All | 1;
        v_AS3_All = 0;
        v_Bonus_pWeakProxy_AS3_All = 0;
        atexit_atonexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v, apArg2);
    }
    Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_lengthSet_Value(apArg1, &v_AS3_All, apArg2);
}

// @f4 0x1420ee680  Scaleform/gfx/as3/as3_object.cpp:2094
void Scaleform_GFx_AS3_Value_Assign_Object(void*, void*);
void* Scaleform_GFx_AS3_Class_GetPrototype();

void Scaleform_GFx_AS3_Class_prototypeGet(void*, void* object)
{
    Scaleform_GFx_AS3_Value_Assign_Object(object, Scaleform_GFx_AS3_Class_GetPrototype());
}

// @f4 0x1420ee870  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_Function {
struct HashTable;

struct HeapAllocInfo {
    int32_t flags;
};

struct TableHolder {
    HashTable* table;
};

// The heap the engine allocates from; Free is vtable slot 0x60 and AllocAutoHeap slot 0x70.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
    virtual void* ShouldTrySmallBlockPools();
    virtual HashTable* AllocAutoHeap(void* owner, size_t size, HeapAllocInfo* info);
};

extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct RefCountedNode {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    uint32_t refCount;
};

struct HashEntry {
    uint32_t key;
    uintptr_t value;
};

struct HashNode {
    int64_t next;
    uint64_t hashValue;
    HashEntry entry;
};

struct HashTable {
    uint64_t count;
    uint64_t mask;
    HashNode nodes[1];
};

void Scaleform_HashSetBase_Clear_Function(HashTable** table, void* owner);
int Scaleform_Alg_UpperBit(uint64_t value);
void Scaleform_HashSetBase_add_HashNode_ulong_GFx_AS3_All(HashTable** table, void* owner, HashEntry* entry, uint64_t hash);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCountedNode* node);

void Scaleform_HashSetBase_setRawCapacity_Function(HashTable** table, void* pheapAddr, uint64_t requested)
{
    if (requested == 0) {
        Scaleform_HashSetBase_Clear_Function(table, pheapAddr);
        return;
    }
    uint64_t capacity;
    if (requested < 8) {
        capacity = 8;
    } else {
        capacity = static_cast<uint64_t>(1) << (Scaleform_Alg_UpperBit(requested - 1) + 1);
    }
    HeapAllocInfo info;
    info.flags = 0x154;
    TableHolder newHash;
    newHash.table = 0;
    newHash.table = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, capacity * sizeof(HashNode) + 16, &info);
    newHash.table->count = 0;
    newHash.table->mask = capacity - 1;
    for (uint64_t i = 0; i != capacity; ++i) {
        newHash.table->nodes[i].next = -2;
    }
    if (*table) {
        uint64_t last = (*table)->mask;
        for (uint64_t i = 0; i <= last; ++i) {
            HashNode* node = &(*table)->nodes[i];
            HashEntry* entry = &node->entry;
            if (node->next != -2) {
                uint64_t hash = 5381;
                for (size_t b = 4; b != 0;) {
                    hash = hash * 0x1003f + reinterpret_cast<const unsigned char*>(&node->entry.key)[--b];
                }
                Scaleform_HashSetBase_add_HashNode_ulong_GFx_AS3_All(&newHash.table, pheapAddr, entry, hash);
                if (entry->value) {
                    if (entry->value & 1) {
                        entry->value = entry->value - 1;
                    } else {
                        RefCountedNode* held = reinterpret_cast<RefCountedNode*>(entry->value);
                        uint32_t count = held->refCount;
                        if (count & 0x3fffff) {
                            held->refCount = count - 1;
                            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
                        }
                    }
                }
                node->next = -2;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(*table);
    }
    *table = newHash.table;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_Function

// @f4 0x1420eea00  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_int64 {
// src: PC_PDB_2019 0x1420eea00

namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int SID>
struct AllocatorLH {};

namespace GFx {

struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

namespace AS3 {

class ASStringNodeHashFunc {
public:
    UPInt operator()(GFx::ASStringNode* const& ps) const
    {
        return (UPInt)ps->HashFlags;
    }
};

} // namespace AS3
} // namespace GFx

template <class C, class U, class H>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        UPInt operator()(const C& key) const { return H()(key); }
    };
    struct NodeAltHashF {
        UPInt operator()(const C& key) const { return H()(key); }
    };
};

template <class C, class HashF>
class HashsetNodeEntry {
public:
    __int64 NextInChain;
    C Value;

    bool IsEmpty() const { return NextInChain == -2; }
};

namespace Alg {
    unsigned char UpperBit(UPInt);
}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        UPInt EntryCount;
        UPInt SizeMask;
        // Entry array follows this structure in memory.
    };

    TableType* pTable;

    HashSetBase() {}

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void Clear();

private:
    template <class K>
    void add(void* pheap, const K& value, UPInt hash);

    void setRawCapacity(void* pheapAddr, UPInt newSize);
};

extern "C" void* const Scaleform_Memory_pGlobalHeap;

} // namespace Scaleform

typedef Scaleform::GFx::ASStringNode NodeKey;
typedef Scaleform::HashNode<NodeKey*, __int64, Scaleform::GFx::AS3::ASStringNodeHashFunc> Node;
typedef Node::NodeHashF NodeHashF;
typedef Node::NodeAltHashF NodeAltHashF;
typedef Scaleform::HashsetNodeEntry<Node, NodeHashF> Entry;
typedef Scaleform::HashSetBase<Node, NodeHashF, NodeAltHashF,
                               Scaleform::AllocatorLH<NodeKey*, 333>, Entry> HashSet;
typedef HashSet::TableType TableType;
typedef Scaleform::UPInt UPInt;

struct AllocInfo { int Id; };

extern "C" void Scaleform_HashSetBase_add_HashNode_GFx_ASStringNode_AS3_All(void* pThis, void* pheap, void const* value, UPInt hash);

void HashSet::setRawCapacity(void* pheapAddr, UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = (UPInt)1 << bits;
    }

    HashSet newHash;
    AllocInfo info;
    info.Id = 0x14d;
    newHash.pTable = 0;
    void** vtbl = *(void***)Scaleform::Scaleform_Memory_pGlobalHeap;
    newHash.pTable = (TableType*)
        ((void* (__fastcall*)(void*, void*, UPInt, AllocInfo*))vtbl[0x70 / 8])
            (Scaleform::Scaleform_Memory_pGlobalHeap, pheapAddr,
             sizeof(TableType) + sizeof(Entry) * newSize, &info);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    UPInt i, n;
    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;
    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            Entry* e = &E(i);
            if (e->IsEmpty() == false)
            {
                Scaleform_HashSetBase_add_HashNode_GFx_ASStringNode_AS3_All(&newHash, pheapAddr, &e->Value, NodeHashF()(e->Value.First));
                e->NextInChain = -2;
            }
        }
        void** vt2 = *(void***)Scaleform::Scaleform_Memory_pGlobalHeap;
        ((void (__fastcall*)(void*, void*))vt2[0x60 / 8])(Scaleform::Scaleform_Memory_pGlobalHeap, pTable);
    }
    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_int64

// @f4 0x1420eeb30  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_WeakProxy {
// src: PC_PDB_2019 0x1420eeb30
// Scaleform/GFx/AS3/AS3_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class GASRefCountBase;
            class WeakProxy;
        }
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::AS3::GASRefCountBase*, Scaleform::GFx::AS3::WeakProxy*, Scaleform::FixedSizeHash<Scaleform::GFx::AS3::GASRefCountBase*> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorGH<Scaleform::GFx::AS3::GASRefCountBase*, 2>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_WeakProxy

// @f4 0x1420eec80  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_MovieDefImpl {
// src: PC_PDB_2019 0x1420eec80
// Scaleform/GFx/AS3/AS3_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    namespace GFx
    {
        class Resource
        {
        public:
            void Release();
        };

        class MovieDefImpl : public Resource
        {
        };

        namespace AS3
        {
            class MovieRoot
            {
            public:
                struct LoadedMovieDefInfo
                {
                    Ptr<MovieDefImpl> pDefImpl;
                    unsigned int UseCnt;
                };
            };
        }
    }
}

typedef Scaleform::HashNode<Scaleform::GFx::MovieDefImpl*, Scaleform::GFx::AS3::MovieRoot::LoadedMovieDefInfo, Scaleform::IdentityHash<Scaleform::GFx::MovieDefImpl*> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::MovieDefImpl*, 2>,
                               Scaleform::HashsetNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_MovieDefImpl

// @f4 0x1420eef90  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_AbcMultinameHash {
// src: PC_PDB_2019 0x1420eef90
// Scaleform/GFx/AS3/AS3_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return (pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        struct ASStringHashFunctor
        {
            UPInt operator()(const ASString& str) const { return str.pNode->HashFlags; }
        };

        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            // src: Scaleform SDK (Kernel/SF_RefCountGC.h)
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

                virtual ~RefCountBaseGC();

                void Release() const
                {
                    if ((RefCount & Mask_RefCount) == 0)
                        return;
                    --RefCount;
                    ReleaseInternal();
                }

            private:
                void ReleaseInternal() const;

            public:
                RefCountBaseGC* pPrev;
                RefCountBaseGC* pNext;
                RefCountCollector<Stat>* pRCC;
                mutable unsigned int RefCount;
            };

            template <class T>
            class SPtr
            {
            public:
                ~SPtr()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                T* operator->() const { return pObject; }

                T* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: Scaleform SDK; layout from Namespace::GetHash (0x1420a6e20), members after Uri not modelled
                    class Namespace : public RefCountBaseGC<328>
                    {
                    public:
                        unsigned int GetHash() const { return (unsigned int)((Uri.pNode->HashFlags & 0x00FFFFFF) << 2) ^ (unsigned int)Kind; }

                        __int64 Kind : 4;
                        const void* pFile;
                        ASString Uri;
                    };
                }
            }

            namespace Abc
            {
                class File;
            }

            // The key's members are not used by this code; their names are placeholders.
            template <class T, int Stat>
            class AbcMultinameHash
            {
            public:
                struct Key
                {
                    const Abc::File* pFile;
                    int Index;
                };
            };

            template <class T, int Stat>
            class MultinameHash
            {
            public:
                struct Key
                {
                    struct HashFunctor
                    {
                        UPInt operator()(const Key& key) const { return key.pNs->GetHash() ^ (key.Name.pNode->HashFlags & 0x00FFFFFF); }
                    };

                    ASString Name;
                    SPtr<const Instances::fl::Namespace> pNs;
                };
            };
        }
    }
}

typedef Scaleform::GFx::AS3::AbcMultinameHash<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, 340>::Key KeyT;
typedef Scaleform::HashNode<KeyT, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>, Scaleform::FixedSizeHash<KeyT> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorLH<KeyT, 340>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_AbcMultinameHash

// @f4 0x1420ef470  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_ulong_ASStringNodePtrHashFunc {
// Shared string node released when its count drops to zero.
struct ASStringNode {
    const char* data;
    void* manager;
    void* next;
    int32_t refCount;
    uint32_t hashFlags;
    void Scaleform_GFx_ASStringNode_ReleaseNode();
};

struct AllocInfo {
    uint32_t statId;
    AllocInfo(uint32_t id) : statId(id) {}
};

class MemoryHeap {
public:
    virtual ~MemoryHeap();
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
    virtual void Free(void* memory);
    virtual void Unk0D();
    virtual void* AllocAutoHeap(const void* heapAddr, size_t size, const AllocInfo* info);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

uint32_t Scaleform_Alg_UpperBit(size_t value);

// Chained hash entry: next index (-2 when empty), string key, value.
struct StringHashEntry {
    int64_t nextInChain;
    ASStringNode* key;
    uint64_t value;

    bool IsEmpty() const { return nextInChain == -2; }
    void Clear()
    {
        ASStringNode* node = key;
        if (node && --node->refCount == 0)
            node->Scaleform_GFx_ASStringNode_ReleaseNode();
        nextInChain = -2;
    }
};

struct StringHashTable {
    uint64_t entryCount;
    uint64_t sizeMask;
};

struct StringHashSet {
    StringHashTable* table;

    StringHashEntry& E(size_t index) { return reinterpret_cast<StringHashEntry*>(table + 1)[index]; }
    void Scaleform_HashSetBase_Clear_ulong_ASStringNodePtrHashFunc();
    void Scaleform_HashSetBase_add_HashNode_Ptr_GFx_AS3_All(void* heapAddr, ASStringNode* const& key, size_t hashValue);
    void Scaleform_HashSetBase_setRawCapacity_ulong_ASStringNodePtrHashFunc(void* heapAddr, size_t newSize);
};

void StringHashSet::Scaleform_HashSetBase_setRawCapacity_ulong_ASStringNodePtrHashFunc(void* pheapAddr, size_t newSize)
{
    if (newSize == 0) {
        Scaleform_HashSetBase_Clear_ulong_ASStringNodePtrHashFunc();
        return;
    }
    if (newSize < 8)
        newSize = 8;
    else
        newSize = static_cast<size_t>(1) << (Scaleform_Alg_UpperBit(newSize - 1) + 1);

    StringHashSet newHash;
    newHash.table = 0;
    AllocInfo info(0x14d);
    newHash.table = static_cast<StringHashTable*>(
        Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(StringHashTable) + sizeof(StringHashEntry) * newSize, &info));
    newHash.table->entryCount = 0;
    newHash.table->sizeMask = newSize - 1;
    for (size_t i = 0; i < newSize; ++i)
        newHash.E(i).nextInChain = -2;

    if (table) {
        size_t n = table->sizeMask;
        for (size_t i = 0; i <= n; ++i) {
            StringHashEntry* e = &E(i);
            if (!e->IsEmpty()) {
                newHash.Scaleform_HashSetBase_add_HashNode_Ptr_GFx_AS3_All(pheapAddr, e->key, e->key->hashFlags);
                e->Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(table);
    }
    table = newHash.table;
    newHash.table = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_ulong_ASStringNodePtrHashFunc

// @f4 0x1420ef5c0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_MovieImpl {
struct MemoryHeap {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(uintptr_t size, const AllocInfo* info);
    virtual void v11();
    virtual void Free(void* ptr);
    virtual void v13();
    virtual void* AllocAutoHeap(const void* thisPtr, uintptr_t size, const AllocInfo* info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern uint8_t Scaleform_Alg_UpperBit(uintptr_t v);
struct ASStringNode; extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct ASStringNode { uint8_t unk00[0x18]; uint32_t refCount; uint32_t hashFlags; };
struct Val { ASStringNode* First; void* Second; };

struct Entry {
    intptr_t NextInChain;
    Val Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Clear() {
        ASStringNode* n = Value.First; if (--n->refCount == 0) { Scaleform_GFx_ASStringNode_ReleaseNode(n); }
        NextInChain = -2;
    }
};

struct HashSetBase {
    TableType* pTable;

    __forceinline Entry& E(uintptr_t index) {
        return *(((Entry*)(pTable + 1)) + index);
    }
    void Scaleform_HashSetBase_setRawCapacity_MovieImpl(void* pmemAddr, uintptr_t newSize);
};

extern void Scaleform_HashSetBase_Clear_MovieImpl(HashSetBase* self);
extern void Scaleform_HashSetBase_add_HashNode_GFx_ASString_AS3_All(HashSetBase* self, void* pmemAddr, const Val& key, uintptr_t hashValue);

// src: PC_PDB_2019 0x1420ef5c0
void HashSetBase::Scaleform_HashSetBase_setRawCapacity_MovieImpl(void* pheapAddr, uintptr_t newSize) {
    if (newSize == 0) {
        Scaleform_HashSetBase_Clear_MovieImpl(this);
        return;
    }
    if (newSize < 8) {
        newSize = 8;
    } else {
        newSize = ((uintptr_t)1) << (Scaleform_Alg_UpperBit(newSize - 1) + 1);
    }

    HashSetBase newHash;
    newHash.pTable = 0;
    AllocInfo info;
    info.StatId = 0x144u;
    newHash.pTable = (TableType*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, sizeof(TableType) + sizeof(Entry) * newSize, &info);
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (uintptr_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }

    if (pTable) {
        for (uintptr_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            Entry* e = &E(i);
            if (!e->IsEmpty()) {
                uintptr_t hashValue = (uintptr_t)e->Value.First->hashFlags;
                Scaleform_HashSetBase_add_HashNode_GFx_ASString_AS3_All(&newHash, pheapAddr, e->Value, hashValue);
                e->Clear();
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_MovieImpl

// @f4 0x1420ef8c0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_Abc {
struct HashTable;

struct HeapAllocInfo {
    int32_t flags;
};

struct TableHolder {
    HashTable* table;
};

// The heap the engine allocates from; Free is vtable slot 0x60 and AllocAutoHeap slot 0x70.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
    virtual void* ShouldTrySmallBlockPools();
    virtual HashTable* AllocAutoHeap(void* owner, size_t size, HeapAllocInfo* info);
};

extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct RefCountedNode {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    uint32_t refCount;
};

struct HashEntry {
    uint32_t key;
    uintptr_t value;
};

struct HashNode {
    int64_t next;
    uint64_t hashValue;
    HashEntry entry;
};

struct HashTable {
    uint64_t count;
    uint64_t mask;
    HashNode nodes[1];
};

void Scaleform_HashSetBase_Clear_Abc(HashTable** table, void* owner);
int Scaleform_Alg_UpperBit(uint64_t value);
void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_5(HashTable** table, void* owner, HashEntry* entry, uint64_t hash);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCountedNode* node);

void Scaleform_HashSetBase_setRawCapacity_Abc(HashTable** table, void* pheapAddr, uint64_t requested)
{
    if (requested == 0) {
        Scaleform_HashSetBase_Clear_Abc(table, pheapAddr);
        return;
    }
    uint64_t capacity;
    if (requested < 8) {
        capacity = 8;
    } else {
        capacity = static_cast<uint64_t>(1) << (Scaleform_Alg_UpperBit(requested - 1) + 1);
    }
    HeapAllocInfo info;
    info.flags = 0x154;
    TableHolder newHash;
    newHash.table = 0;
    newHash.table = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, capacity * sizeof(HashNode) + 16, &info);
    newHash.table->count = 0;
    newHash.table->mask = capacity - 1;
    for (uint64_t i = 0; i != capacity; ++i) {
        newHash.table->nodes[i].next = -2;
    }
    if (*table) {
        uint64_t last = (*table)->mask;
        for (uint64_t i = 0; i <= last; ++i) {
            HashNode* node = &(*table)->nodes[i];
            HashEntry* entry = &node->entry;
            if (node->next != -2) {
                uint64_t hash = 5381;
                for (size_t b = 4; b != 0;) {
                    hash = hash * 0x1003f + reinterpret_cast<const unsigned char*>(&node->entry.key)[--b];
                }
                Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_All_5(&newHash.table, pheapAddr, entry, hash);
                if (entry->value) {
                    if (entry->value & 1) {
                        entry->value = entry->value - 1;
                    } else {
                        RefCountedNode* held = reinterpret_cast<RefCountedNode*>(entry->value);
                        uint32_t count = held->refCount;
                        if (count & 0x3fffff) {
                            held->refCount = count - 1;
                            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
                        }
                    }
                }
                node->next = -2;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(*table);
    }
    *table = newHash.table;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_Abc

// @f4 0x1420efa50  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_ASStringNode_ASStringNodePtrHashFunc {
// src: PC_PDB_2019 0x1420efa50
// Scaleform/GFx/AS3/AS3_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }
}

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class ASStringNodePtrHashFunc
            {
            public:
                UPInt operator()(const Ptr<ASStringNode>& str) const { return str->HashFlags; }
            };
        }
    }
}

typedef Scaleform::HashSetBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, Scaleform::GFx::AS3::ASStringNodePtrHashFunc, Scaleform::GFx::AS3::ASStringNodePtrHashFunc,
                               Scaleform::AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, 340>,
                               Scaleform::HashsetEntry<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, Scaleform::GFx::AS3::ASStringNodePtrHashFunc> > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_ASStringNode_ASStringNodePtrHashFunc

// @f4 0x1420efba0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_SPtr_GASRefCountBase {
struct HashTable;

struct HeapAllocInfo {
    int32_t flags;
};

struct TableHolder {
    HashTable* table;
};

// The heap the engine allocates from; Free is vtable slot 0x60 and AllocAutoHeap slot 0x70.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
    virtual void* ShouldTrySmallBlockPools();
    virtual HashTable* AllocAutoHeap(void* owner, size_t size, HeapAllocInfo* info);
};

extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct RefCountedNode {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    uint32_t refCount;
};

struct HashNode {
    int64_t next;
    uint64_t hashValue;
    uintptr_t value;
};

struct HashTable {
    uint64_t count;
    uint64_t mask;
    HashNode nodes[1];
};

void Scaleform_HashSetBase_Clear_GASRefCountBase(HashTable** table, void* owner);
int Scaleform_Alg_UpperBit(uint64_t value);
void Scaleform_HashSetBase_add_SPtr_GASRefCountBase(HashTable** table, void* owner, uintptr_t* value, uint64_t hash);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCountedNode* node);

void Scaleform_HashSetBase_setRawCapacity_SPtr_GASRefCountBase(HashTable** table, void* pheapAddr, uint64_t requested)
{
    if (requested == 0) {
        Scaleform_HashSetBase_Clear_GASRefCountBase(table, pheapAddr);
        return;
    }
    uint64_t capacity;
    if (requested < 8) {
        capacity = 8;
    } else {
        capacity = static_cast<uint64_t>(1) << (Scaleform_Alg_UpperBit(requested - 1) + 1);
    }
    HeapAllocInfo info;
    info.flags = 2;
    TableHolder newHash;
    newHash.table = 0;
    newHash.table = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, capacity * sizeof(HashNode) + 16, &info);
    newHash.table->count = 0;
    newHash.table->mask = capacity - 1;
    for (uint64_t i = 0; i != capacity; ++i) {
        newHash.table->nodes[i].next = -2;
    }
    if (*table) {
        uint64_t last = (*table)->mask;
        for (uint64_t i = 0; i <= last; ++i) {
            HashNode* node = &(*table)->nodes[i];
            if (node->next != -2) {
                uint64_t hash = 5381;
                for (size_t b = 8; b != 0;) {
                    hash = hash * 0x1003f + reinterpret_cast<const unsigned char*>(&node->value)[--b];
                }
                Scaleform_HashSetBase_add_SPtr_GASRefCountBase(&newHash.table, pheapAddr, &node->value, hash);
                if (node->value) {
                    if (node->value & 1) {
                        node->value = node->value - 1;
                    } else {
                        RefCountedNode* held = reinterpret_cast<RefCountedNode*>(node->value);
                        uint32_t count = held->refCount;
                        if (count & 0x3fffff) {
                            held->refCount = count - 1;
                            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
                        }
                    }
                }
                node->next = -2;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(*table);
    }
    *table = newHash.table;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_SPtr_GASRefCountBase

// @f4 0x1420efd40  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_GlobalObjectScript {
struct HashTable;

struct HeapAllocInfo {
    int32_t flags;
};

struct TableHolder {
    HashTable* table;
};

// The heap the engine allocates from; Free is vtable slot 0x60 and AllocAutoHeap slot 0x70.
class IMemoryHeap {
public:
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* memory, size_t size, uint32_t alignment);
    virtual size_t GetSize();
    virtual size_t GetFreeSize();
    virtual size_t GetLargestFreeBlock();
    virtual size_t GetTotalFreeSize();
    virtual void SetFull();
    virtual void ClearFull();
    virtual const char* GetName();
    virtual void SetName(const char* name);
    virtual void* GetHandle();
    virtual void* GetParent();
    virtual void Free(void* memory);
    virtual void* ShouldTrySmallBlockPools();
    virtual HashTable* AllocAutoHeap(void* owner, size_t size, HeapAllocInfo* info);
};

extern IMemoryHeap* Scaleform_Memory_pGlobalHeap;

struct RefCountedNode {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    uint32_t refCount;
};

struct HashNode {
    int64_t next;
    uint64_t hashValue;
    uintptr_t value;
};

struct HashTable {
    uint64_t count;
    uint64_t mask;
    HashNode nodes[1];
};

void Scaleform_HashSetBase_Clear_GlobalObjectScript(HashTable** table, void* owner);
int Scaleform_Alg_UpperBit(uint64_t value);
void Scaleform_HashSetBase_add_GlobalObjectScript(HashTable** table, void* owner, uintptr_t* value, uint64_t hash);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefCountedNode* node);

void Scaleform_HashSetBase_setRawCapacity_GlobalObjectScript(HashTable** table, void* pheapAddr, uint64_t requested)
{
    if (requested == 0) {
        Scaleform_HashSetBase_Clear_GlobalObjectScript(table, pheapAddr);
        return;
    }
    uint64_t capacity;
    if (requested < 8) {
        capacity = 8;
    } else {
        capacity = static_cast<uint64_t>(1) << (Scaleform_Alg_UpperBit(requested - 1) + 1);
    }
    HeapAllocInfo info;
    info.flags = 2;
    TableHolder newHash;
    newHash.table = 0;
    newHash.table = Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, capacity * sizeof(HashNode) + 16, &info);
    newHash.table->count = 0;
    newHash.table->mask = capacity - 1;
    for (uint64_t i = 0; i != capacity; ++i) {
        newHash.table->nodes[i].next = -2;
    }
    if (*table) {
        uint64_t last = (*table)->mask;
        for (uint64_t i = 0; i <= last; ++i) {
            HashNode* node = &(*table)->nodes[i];
            if (node->next != -2) {
                uint64_t hash = 5381;
                for (size_t b = 8; b != 0;) {
                    hash = hash * 0x1003f + reinterpret_cast<const unsigned char*>(&node->value)[--b];
                }
                Scaleform_HashSetBase_add_GlobalObjectScript(&newHash.table, pheapAddr, &node->value, hash);
                if (node->value) {
                    if (node->value & 1) {
                        node->value = node->value - 1;
                    } else {
                        RefCountedNode* held = reinterpret_cast<RefCountedNode*>(node->value);
                        uint32_t count = held->refCount;
                        if (count & 0x3fffff) {
                            held->refCount = count - 1;
                            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(held);
                        }
                    }
                }
                node->next = -2;
            }
        }
        Scaleform_Memory_pGlobalHeap->Free(*table);
    }
    *table = newHash.table;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_GlobalObjectScript

// @f4 0x1420efee0  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_ASString_AllocatorDH {
// src: PC_PDB_2019 0x1420efee0
// Scaleform/GFx/AS3/AS3_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}


namespace Scaleform
{
    template <class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        C* operator->() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };
    }
}

// FixedSizeHash<ASString>::operator() was folded into another instantiation's name (0x142074d60).
Scaleform::UPInt Scaleform_FixedSizeHash_Scaleform_GFx_ASString_operator_call(const void* pHash, const void* pData);

template <>
inline Scaleform::UPInt Scaleform::FixedSizeHash<Scaleform::GFx::ASString>::operator()(const Scaleform::GFx::ASString& data) const
{
    return Scaleform_FixedSizeHash_Scaleform_GFx_ASString_operator_call(this, &data);
}

typedef Scaleform::HashSetBase<Scaleform::GFx::ASString, Scaleform::FixedSizeHash<Scaleform::GFx::ASString>, Scaleform::FixedSizeHash<Scaleform::GFx::ASString>,
                               Scaleform::AllocatorDH<Scaleform::GFx::ASString, 2>,
                               Scaleform::HashsetCachedEntry<Scaleform::GFx::ASString, Scaleform::FixedSizeHash<Scaleform::GFx::ASString> > > HashSetType;

template <>
void HashSetType::setRawCapacity(void* pheapAddr, Scaleform::UPInt newSize)
{
    if (newSize == 0)
    {
        Clear();
        return;
    }

    if (newSize < 8)
        newSize = 8;
    else
    {
        int bits = Scaleform::Alg::UpperBit(newSize - 1) + 1;
        newSize = Scaleform::UPInt(1) << bits;
    }

    SelfType newHash;
    newHash.pTable = (TableType*)AllocatorType::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryType) * newSize);

    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    Scaleform::UPInt i, n;

    for (i = 0; i < newSize; i++)
        newHash.E(i).NextInChain = -2;

    if (pTable)
    {
        for (i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            EntryType* e = &E(i);
            if (e->IsEmpty() == false)
            {
                newHash.Add(pheapAddr, e->Value);
                e->Clear();
            }
        }

        AllocatorType::Free(pTable);
    }

    pTable = newHash.pTable;
    newHash.pTable = 0;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_ASString_AllocatorDH

// @f4 0x142b15050  Scaleform/kernel/sf_allocator.h:291
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_AS3_All()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}

// @f4 0x142b15090  Scaleform/gfx/as3/as3_traits.cpp:1362
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Class_1358 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Class_prototypeGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Class_1358)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Class_1358()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Class_1358 = &Handler::Scaleform_GFx_AS3_Class_prototypeGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Class_1358

// @f4 0x142b150c0  Scaleform/gfx/as3/as3_traits.cpp:1363
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Method {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Class_lengthGet();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Method)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Method()
{
    Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Method = &Handler::Scaleform_GFx_AS3_Class_lengthGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Scaleform_GFx_AS3_Class_1359_long_Method

// @f4 0x142b150f0  Scaleform/gfx/as3/as3_traits.cpp:1364
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Class_1360 {
// A class with two bases: a pointer to one of its members is a function address plus a this adjustment.
struct Handler : FirstBase, SecondBase {
    void Scaleform_GFx_AS3_Class_toString();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Class_1360)();

// Static initialiser: stores a pointer to a member function into a global.
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Class_1360()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Class_1360 = &Handler::Scaleform_GFx_AS3_Class_toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Class_1360

// @f4 0x142b15120  Scaleform/gfx/as3/as3_traits.cpp:1379
extern const char* Scaleform_GFx_AS3_NS_AS3;
extern const void* tit_2;
extern const void* tit_4;

extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_AS3hasOwnProperty();
extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_AS3propertyIsEnumerable();

struct ObjectThunkInfo
{
    typedef void (*TThunkFunc)(const ObjectThunkInfo&, void*&, const void*&, void*&, unsigned int, const void*);
    TThunkFunc Method;
    const void* const* ArgType;
    const char* Name;
    const char* NamespaceName;
    uint64_t Flags;
    const void* DefArgValue;
};

extern ObjectThunkInfo ti_AS3_All[3];

// src: PC_PDB_2019 0x142b15120
void init_Scaleform_GFx_AS3_ClassTraits_ti()
{
    ti_AS3_All[0].NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    memset(&ti_AS3_All[0].DefArgValue, 0, sizeof(ti_AS3_All[0].DefArgValue));

    ti_AS3_All[1].Method = reinterpret_cast<ObjectThunkInfo::TThunkFunc>(&Scaleform_GFx_AS3_Instances_fl_Object_AS3hasOwnProperty);
    ti_AS3_All[1].ArgType = &tit_2;
    ti_AS3_All[1].Name = "hasOwnProperty";
    ti_AS3_All[1].NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    ti_AS3_All[1].Flags = 0x240;
    memset(&ti_AS3_All[1].DefArgValue, 0, sizeof(ti_AS3_All[1].DefArgValue));

    ti_AS3_All[2].Method = reinterpret_cast<ObjectThunkInfo::TThunkFunc>(&Scaleform_GFx_AS3_Instances_fl_Object_AS3propertyIsEnumerable);
    ti_AS3_All[2].ArgType = &tit_4;
    ti_AS3_All[2].Name = "propertyIsEnumerable";
    ti_AS3_All[2].NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    ti_AS3_All[2].Flags = 0x240;
    memset(&ti_AS3_All[2].DefArgValue, 0, sizeof(ti_AS3_All[2].DefArgValue));
}

// @f4 0x142c010a0
namespace ns_atexit_Scaleform_GFx_AS3_Value_GetNull_v {
struct MemoryHeap {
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
    virtual void s12(__int64);
};

extern unsigned char v_AS3_All_2[];
extern unsigned char v_Bonus_pWeakProxy_AS3_All_2[];
extern unsigned char v_value_VNumber_AS3_All_2[];
extern unsigned char v_value_VS_2_VObj_AS3_All_2[];
extern unsigned char Scaleform_Memory_pGlobalHeap[];
int Scaleform_GFx_AS3_Value_ReleaseInternal(__int64);
static inline void Help_1(__int64& v1007, __int64 v1006, __int64 v1005)
{
    v1007 = (__int64)(*(__int64*)((char*)(v1006)));
    ((MemoryHeap*)(v1006))->s12((__int64)(v1005));
}

int atexit_Scaleform_GFx_AS3_Value_GetNull_v(void)
{
    unsigned int v1001;
    unsigned int v1002;
    unsigned int v1003;
    unsigned int v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1021;
    __int64 v1007;

    __int64 v1022;
    unsigned char t2;
    int t8;
    v1001 = (unsigned int)((int)(*(int*)v_AS3_All_2));
    v1002 = (unsigned int)(v1001);
    v1003 = (unsigned int)(v1002 & (unsigned int)31);
    if ((signed char)((unsigned char)(v1003)) > (signed char)9) {
        v1004 = (unsigned int)(v1001 >> (unsigned char)9);
        t2 = (unsigned char)((unsigned char)(v1004) & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            v1005 = (__int64)((__int64)(*(__int64*)v_Bonus_pWeakProxy_AS3_All_2));
            *(int*)((char*)(v1005)) -= (int)1;
            if ((int)*(int*)((char*)(v1005)) == (int)0) {
                v1006 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                v1007 = (__int64)(*(__int64*)((char*)(v1006)));
                ((MemoryHeap*)(v1006))->s12((__int64)(v1005));
            }
            v1021 = (unsigned int)((unsigned int)0);
            *(__int64*)v_Bonus_pWeakProxy_AS3_All_2 = (__int64)(v1021);
            *(int*)v_AS3_All_2 = (int)((int)(*(int*)v_AS3_All_2) & (int)(-544));

            *(__int64*)v_value_VNumber_AS3_All_2 = (__int64)(v1021);
            *(__int64*)v_value_VS_2_VObj_AS3_All_2 = (__int64)(v1021);
            return (int)((int)(v1021));
        }
        v1022 = (__int64)((__int64)v_AS3_All_2);
        t8 = (int)Scaleform_GFx_AS3_Value_ReleaseInternal((__int64)(v1022));
        return (int)(t8);
    }
    return (int)((int)(v1003));
}
}   // namespace ns_atexit_Scaleform_GFx_AS3_Value_GetNull_v

// @f4 0x142c01110
namespace ns_atexit_Scaleform_GFx_AS3_Value_GetUndefined_v {
struct MemoryHeap {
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
    virtual void s12(__int64);
};

extern unsigned char v_AS3_All[];
extern unsigned char v_Bonus_pWeakProxy_AS3_All[];
extern unsigned char v_value_VNumber_AS3_All[];
extern unsigned char v_value_VS_2_VObj_AS3_All[];
extern unsigned char Scaleform_Memory_pGlobalHeap[];
int Scaleform_GFx_AS3_Value_ReleaseInternal(__int64);

int atexit_Scaleform_GFx_AS3_Value_GetUndefined_v(void)
{
    unsigned int v1001;
    unsigned int v1002;
    unsigned int v1003;
    __int64 v1005;
    unsigned int v1004;

    __int64 v1006;
    __int64 v1007;
    __int64 v1021;
    __int64 v1022;
    unsigned char t2;
    int t8;
    v1001 = (unsigned int)((int)(*(int*)v_AS3_All));
    v1002 = (unsigned int)(v1001);
    v1003 = (unsigned int)(v1002 & (unsigned int)31);
    if ((signed char)((unsigned char)(v1003)) > (signed char)9) {
        v1004 = (unsigned int)(v1001 >> (unsigned char)9);
        t2 = (unsigned char)((unsigned char)(v1004) & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            v1005 = (__int64)((__int64)(*(__int64*)v_Bonus_pWeakProxy_AS3_All));
            *(int*)((char*)(v1005)) -= (int)1;
            if ((int)*(int*)((char*)(v1005)) == (int)0) {
                v1006 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                v1007 = (__int64)(*(__int64*)((char*)(v1006)));
                ((MemoryHeap*)(v1006))->s12((__int64)(v1005));
            }
            v1021 = (unsigned int)((unsigned int)0);
            *(__int64*)v_Bonus_pWeakProxy_AS3_All = (__int64)(v1021);
            *(int*)v_AS3_All = (int)((int)(*(int*)v_AS3_All) & (int)(-544));

            *(__int64*)v_value_VNumber_AS3_All = (__int64)(v1021);
            *(__int64*)v_value_VS_2_VObj_AS3_All = (__int64)(v1021);
            return (int)((int)(v1021));
        }
        v1022 = (__int64)((__int64)v_AS3_All);
        t8 = (int)Scaleform_GFx_AS3_Value_ReleaseInternal((__int64)(v1022));
        return (int)(t8);
    }
    return (int)((int)(v1003));
}
}   // namespace ns_atexit_Scaleform_GFx_AS3_Value_GetUndefined_v

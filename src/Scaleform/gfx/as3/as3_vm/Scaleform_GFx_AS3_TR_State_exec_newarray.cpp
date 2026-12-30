#include "f4_common.h"
#include <new>

namespace Scaleform {
template <class T, int Stat> struct AllocatorDH;
struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <class T, class Allocator, class Policy>
class ArrayDataBase {
public:
    T* Data;
    size_t Size;
    Policy PolicyData;

    void ResizeNoConstruct(const void* heap, size_t newSize);
};

template <class T, int Stat, class Policy>
class ArrayDH : public ArrayDataBase<T, AllocatorDH<T, Stat>, Policy> {
    const void* Heap;

public:
    void PushBack(const T& item)
    {
        this->ResizeNoConstruct(Heap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(item);
    }
};

namespace GFx {
namespace AS3 {
namespace Abc {
namespace Code {
enum OpCode { op_newarray = 0x56 };
}
}

namespace InstanceTraits {
class Traits;
}

class Value {
    enum Kind { kInstanceTraits = 8 };

    unsigned long Flags;
    void* Bonus;
    union VU {
        InstanceTraits::Traits* pTraits;
        struct ClosurePayload {
            InstanceTraits::Traits* first;
            uintptr_t second;
        } pair;
    } value;

public:
    explicit Value(InstanceTraits::Traits* traits) : Flags(kInstanceTraits), Bonus(nullptr) { value.pTraits = traits; }
    Value(const Value& source)
    {
        value.pTraits = source.value.pTraits;
        Flags = source.Flags;
        memcpy(&value.pair.second, &source.value.pair.second, sizeof(value.pair.second));
        Bonus = source.Bonus;
    }
};

typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ValueArray;

namespace ClassTraits {
namespace fl {
class Array {
public:
    InstanceTraits::Traits* GetInstanceTraits() const
    {
        return *reinterpret_cast<InstanceTraits::Traits* const*>(reinterpret_cast<const char*>(this) + 0xC8);
    }
};
}
}

class VM {
public:
    const ClassTraits::fl::Array& GetArrayTraits() const
    {
        return **reinterpret_cast<const ClassTraits::fl::Array* const*>(reinterpret_cast<const char*>(this) + 0x218);
    }
};

class VMAbcFile {
public:
    VM& GetVM() const { return **reinterpret_cast<VM* const*>(reinterpret_cast<const char*>(this) + 0x28); }
};

class CallFrame {
public:
    const VMAbcFile& GetFile() const
    {
        return **reinterpret_cast<const VMAbcFile* const*>(reinterpret_cast<const char*>(this) + 0x28);
    }
};

namespace TR {
class State;
}

class Tracer {
    void PushNewOpCode(Abc::Code::OpCode opcode, uint64_t operand);
    friend class TR::State;

public:
    VM& GetVM() const
    {
        const CallFrame& CF = **reinterpret_cast<const CallFrame* const*>(reinterpret_cast<const char*>(this) + 0x20);
        return CF.GetFile().GetVM();
    }
};

namespace TR {
class State {
    Tracer* pTracer;
    uint64_t BCP;
    uint64_t OpcodeCP;
    ValueArray Registers;
    ValueArray OpStack;

public:
    void exec_newarray(unsigned long arr_size);
};

class ReadArgs {
    VM& Vm;
    State& TraceState;
    unsigned ArgNum;
    uint64_t SavedStackSize;
    ValueArray CallArgs;
    Value FixedArr[8];

public:
    ReadArgs(VM& vm, State& state, unsigned long count);
    ~ReadArgs();
};

// src: PC_PDB_2019 0x1420e8fc0
void State::exec_newarray(unsigned long arr_size)
{
    pTracer->PushNewOpCode(Abc::Code::op_newarray, arr_size);
    ReadArgs args(pTracer->GetVM(), *this, arr_size);
    OpStack.PushBack(Value(pTracer->GetVM().GetArrayTraits().GetInstanceTraits()));
}
}
}
}
}

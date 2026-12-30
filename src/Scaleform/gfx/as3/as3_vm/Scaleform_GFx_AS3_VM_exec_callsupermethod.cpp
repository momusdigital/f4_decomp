#include "f4_common.h"

// src: Reasoned layout from the virtual heap operations.
namespace Scaleform {
struct AllocInfo;
class MemoryHeap {
public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void SetLimitHandler(LimitHandler*);
    virtual void SetLimit(size_t);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t, size_t, const AllocInfo*);
    virtual void* Alloc(size_t, const AllocInfo*);
    virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo*);
    virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*);
    virtual void* Realloc(void*, size_t);
    virtual MemoryHeap* GetAllocHeap(const void*);
    virtual void Free(void*);
};

// src: Reasoned from the heap-backed arrays in the VM and argument reader.
struct ArrayDefaultPolicy {
    size_t Capacity;
};

template<class T, unsigned Stat, class Policy>
class ArrayDH {
public:
    T* Data;
    size_t Size;
    Policy CapacityPolicy;
    MemoryHeap* Heap;
};

namespace GFx {
class ASStringManager;

// src: Reasoned from the string release operation.
struct ASStringNode {
    const char* Data;
    ASStringManager* Manager;
    ASStringNode* Next;
    int RefCount;

    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

namespace AS3 {
class VM;
class Value;
class FlashUI;
class StringManager;
class RefCountCollector;
class XMLSupport;
class Class;
class VTable;
struct TypeInfo;

extern const TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;
extern const TypeInfo Scaleform_GFx_AS3_fl_ReferenceErrorTI;
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: Reasoned from the weak-reference release operation.
class WeakProxy {
public:
    void Release()
    {
        if (--RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }

private:
    unsigned RefCount;
};

// src: Reasoned from the operand stack and value register layouts.
class ValueStack {
public:
    Value* Top;

private:
    struct Page;
    Value* Reserved;
    Page* CurrentPage;
    Page* FreePages;
};

class ValueRegisterFile {
    struct Page;
    Value* Registers;
    Page* CurrentPage;
    Page* FreePages;
    Value* Reserved;
    MemoryHeap* Heap;
};

// src: Reasoned from the value kind tests and the value moved from the stack.
class Value {
public:
    explicit Value(ValueStack& stack)
    {
        Flags = stack.Top->Flags;
        Storage.Aux = stack.Top->Storage.Aux;
        Storage.Data = stack.Top->Storage.Data;
        --stack.Top;
    }

    unsigned GetFlags() const { return Flags; }

    void Release(unsigned flags)
    {
        if (GetKind(flags) > LastUnmanagedKind) {
            if (static_cast<unsigned char>(flags >> WeakRefShift) & 1) {
                Storage.Aux.Proxy->Release();
                Flags &= ~(KindMask | WeakRefMask);
                Storage.Data.Extra = 0;
                Storage.Aux.Proxy = 0;
                Storage.Data.Object = 0;
            } else {
                ReleaseInternal();
            }
        }
    }

    bool IsNull(unsigned flags) const
    {
        Kind kind = GetKind(flags);
        return ((kind >= FirstObjectKind && kind <= LastObjectKind) || kind == NullableKind) &&
               Storage.Data.Object == 0;
    }

    bool IsNullOrUndefined(unsigned flags) const { return GetKind(flags) == Undefined || IsNull(flags); }

private:
    enum Kind {
        Undefined = 0,
        LastUnmanagedKind = 9,
        NullableKind = 10,
        FirstObjectKind = 12,
        LastObjectKind = 15
    };

    enum FlagMask { KindMask = 0x1f, WeakRefShift = 9, WeakRefMask = 1 << WeakRefShift };

    static Kind GetKind(unsigned flags) { return static_cast<Kind>(flags & KindMask); }
    void ReleaseInternal();

    unsigned Flags;
    union Auxiliary {
        WeakProxy* Proxy;
        void* Namespace;
    };
    struct Payload {
        void* Object;
        uintptr_t Extra;
    };
    struct ReferenceStorage {
        Auxiliary Aux;
        Payload Data;
    } Storage;
};

// src: Reasoned from the local argument buffer and its heap allocation.
class ReadArgs {
public:
    ReadArgs(VM& vm, unsigned long arg_count);
    ~ReadArgs();

    VM& GetVM() const { return Vm; }
    ValueStack& GetStack() const { return Stack; }
    const Value* GetArgs() const { return Count > LocalCapacity ? HeapArgs.Data : LocalArgs; }

private:
    enum { LocalCapacity = 8 };

    VM& Vm;
    ValueStack& Stack;
    unsigned Count;
    Value LocalArgs[LocalCapacity];
    ArrayDH<Value, 2, ArrayDefaultPolicy> HeapArgs;
};

// src: Reasoned from the base-class sizes and the slot lookup symbols.
class GASRefCountBase {
protected:
    virtual ~GASRefCountBase();
    uintptr_t RefCountAndFlags;
    RefCountCollector* Collector;
    GASRefCountBase* Next;
    GASRefCountBase* Prev;
};

class Slots {
    struct Pair;
    Pair* SlotData;
    size_t SlotCount;
    size_t SlotCapacity;
    void* SlotIndex;
    size_t FirstFreeSlot;
    size_t NextSlot;
};

// src: PC_PDB_2019 0x1420e0580
class Traits : public GASRefCountBase, public Slots {
public:
    const Traits* GetParent() const { return pParent; }

private:
    intptr_t FirstOwnSlotInd;
    size_t FixedValueSlotNumber;
    unsigned MemSize;
    int64_t Flags;
    int TraitsType;
    VM* pVM;
    Class* pConstructor;
    const Traits* pParent;
};

// src: PC_PDB_2019 0x1420e0580
class VM {
public:
    virtual ~VM();
    void exec_callsupermethod(const Traits& ot, unsigned long method_index, unsigned long arg_count);

    enum ErrorID {
        NullPointerError = 1009,
        UndefinedPointerError = 1010,
        IllegalSuperCallError = 1035
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error()
        {
            Message->Release();
        }

    private:
        ErrorID Id;
        ASStringNode* Message;
    };

    void ThrowTypeError(const Error& error) { ThrowErrorInternal(error, Scaleform_GFx_AS3_fl_TypeErrorTI); }
    void ThrowVerifyError(const Error& error) { ThrowErrorInternal(error, Scaleform_GFx_AS3_fl_ReferenceErrorTI); }

private:
    void ThrowErrorInternal(const Error&, const TypeInfo&);
    void ExecuteVTableIndUnsafe(unsigned long, const Traits&, Value&, unsigned, const Value*);

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    struct GCGuard {
        RefCountCollector* Collector;
    } GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    XMLSupport* XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
};

// src: Reasoned from the argument reader that also pops the receiver.
class ReadArgsObject : public ReadArgs {
public:
    ReadArgsObject(VM& vm, unsigned long arg_count)
        : ReadArgs(vm, arg_count), Object(GetStack())
    {}

    Value& GetObject() { return Object; }

private:
    Value Object;
};

// src: PC_PDB_2019 0x1420e0580
void VM::exec_callsupermethod(const Traits& ot, unsigned long method_index, unsigned long arg_count)
{
    ReadArgsObject args(*this, arg_count);
    Value& receiver = args.GetObject();

    unsigned flags = receiver.GetFlags();
    if (receiver.IsNullOrUndefined(flags)) {
        args.GetVM().ThrowTypeError(Error(receiver.IsNull(flags) ? NullPointerError : UndefinedPointerError,
                                         args.GetVM()));
        flags = receiver.GetFlags();
    }

    if (HandleException) {
        receiver.Release(flags);
        return;
    }

    const Traits* parent = ot.GetParent();
    if (!parent)
        ThrowVerifyError(Error(IllegalSuperCallError, *this));
    else
        ExecuteVTableIndUnsafe(method_index, *parent, receiver, arg_count, args.GetArgs());

    receiver.Release(receiver.GetFlags());
}
}
}
}

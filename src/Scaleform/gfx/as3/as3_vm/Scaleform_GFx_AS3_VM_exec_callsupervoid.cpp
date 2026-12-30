#include "f4_common.h"

// src: PC_PDB_2019 0x1420e0780 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its slots up to Free)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (Free)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (class template, Free: the dynamic-heap allocator frees in the global heap)
    template <int Tag>
    class AllocatorBaseDH
    {
    public:
        static void Free(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (class template, DestructArray)
    template <class ElemT>
    class ConstructorMov
    {
    public:
        // the objects destroyed from the last one back
        static void DestructArray(ElemT* p, size_t count)
        {
            p += count - 1;
            for (size_t done = 0; done < count; ++done, --p)
                p->~ElemT();
        }
    };

    // src: PDB 1.10.155 (struct template, the allocator over those bases)
    template <class ElemT, int Tag>
    struct AllocatorDH : AllocatorBaseDH<Tag>, ConstructorMov<ElemT>
    {
    };

    // src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy, the destructor)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef ElemT ValueType;

        ~ArrayDataBase()
        {
            AllocT::DestructArray(Data, Size);
            AllocT::Free(Data);
        }

        ElemT* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, the array data with a heap pointer)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataDH : ArrayDataBase<ElemT, AllocT, PolicyT>
    {
        const MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (class template, the array over its data, GetDataPtr)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        typedef typename ArrayDataT::ValueType ValueType;

        const ValueType* GetDataPtr() const { return Data.Data; }
        ValueType* GetDataPtr() { return Data.Data; }

        ArrayDataT Data;
    };

    template <class ElemT, int Tag, class PolicyT>
    class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
    {
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
        };

        // src: PDB 1.10.155 (class, base, the destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;
            struct TypeInfo;

            namespace Abc
            {
                class Multiname;
            }

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // SetState, IsRefCntZero, Decrement, AddRef, Release, ReleaseInternal, the States enumerators); the
            // reference count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000
            // (literals, the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                unsigned int Decrement() const { return (--RefCount) & 0x3fffffu; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy)
            // the library defines it after the class
            template <int Id>
            inline void RefCountBaseGC<Id>::Release() const
            {
                if (IsRefCntZero())
                    return;

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject, the destructor, Release); a pointer with its low bit set
            // holds no reference
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void AddRef() const { ++RefCount; }

                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, operator!)
            class CheckResult
            {
            public:
                CheckResult(bool passed) : Result(passed) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            class VSBase;

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, GetKind, IsString, IsObject, IsNull, IsUndefined, IsNullOrUndefined, the weak-reference and
            // kind helpers, AddRef, AddRefString, AddRefObject, AddRefClosure, AddRefInternal, AddRefWeakRef, Release,
            // ReleaseInternal, ReleaseWeakRef, SetKind, SetWeakRef, GetUndefined)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                Value() : Flags(0), Bonus() {}

                static const Value& GetUndefined();
                Value(const Value& other)
                    : Flags(other.Flags)
                    , Bonus(other.Bonus)
                    , value(other.value)
                {
                    other.AddRef();
                }
                // the top value of the stack, taken off it
                Value(VSBase& stack);
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType k) { return k == kString; }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }

                // a null object or string value
                bool IsNull() const
                {
                    const KindType valueKind = GetKind();
                    return (IsObject(valueKind) || IsString(valueKind)) && value.VS._1.VObj == 0;
                }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructor)
                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kind); }
                void SetWeakRef(bool weak) { Flags = (Flags & ~0x200) | (-static_cast<long>(weak) & 0x200); }

                void AddRefString() const { value.VS._1.VStr->AddRef(); }
                void AddRefObject() const;
                void AddRefClosure() const;
                void AddRefInternal() const;
                void ReleaseInternal();

                void AddRefWeakRef() const;
                void ReleaseWeakRef();

                void AddRef() const
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            AddRefWeakRef();
                        else
                            AddRefInternal();
                    }
                }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (class, base)
            class Object : public GASRefCountBase
            {
            };

            // src: PC_PDB_2019 0x14207db20 (function name; kept copy)
            // The object a value holds, with a reference taken (the library defines it in its header after the object class)
            inline void Value::AddRefObject() const
            {
                if (value.VS._1.VObj)
                    value.VS._1.VObj->AddRef();
            }

            // src: PC_PDB_2019 0x14207dac0 (function name; kept copy)
            // The object of a closure value, with a reference taken (the library defines it in its header after the object
            // class)
            inline void Value::AddRefClosure() const
            {
                if (value.VS._2.VObj)
                    value.VS._2.VObj->AddRef();
            }

            // src: PC_PDB_2019 0x14207dae0 (function name)
            // @f4-second-body 0x14207dae0
            // A reference taken on whatever the value's kind holds
            void Value::AddRefInternal() const
            {
                switch (GetKind())
                {
                case kString:
                    AddRefString();
                    break;
                case kNamespace:
                case kObject:
                case kClass:
                case kFunction:
                case kThunkFunction:
                    AddRefObject();
                    break;
                case kThunkClosure:
                case kVTableIndClosure:
                    AddRefClosure();
                    break;
                default:
                    break;
                }
            }

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak reference let go: the proxy's count drops and the value becomes undefined
            // written after the Scaleform GFx 4.3 source
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PC_PDB_2019 0x14207db50 (function name)
            // @f4-second-body 0x14207db50
            // One more reference on the weak proxy
            void Value::AddRefWeakRef() const
            {
                Bonus.pWeakProxy->AddRef();
            }

            // src: PC_PDB_2019 0x1420ae1d0 (function name)
            // @f4-second-body 0x1420ae1d0
            // written after the Scaleform GFx 4.3 source
            const Value& Value::GetUndefined()
            {
                static Value v;

                return v;
            }

            // src: PDB 1.10.155 (class, members pCurrent and pStack, Release0)
            class VSBase
            {
                friend class Value;

            public:
                void Release0() { --pCurrent; }

            protected:
                Value* pCurrent;
                Value* pStack;
            };

            // the top value of the stack moves into the new value, and the stack drops it (the library defines it in its
            // header after the stack class, forced inline)
            __forceinline Value::Value(VSBase& stack)
                : Flags(stack.pCurrent->Flags)
                , Bonus(stack.pCurrent->Bonus)
                , value(stack.pCurrent->value)
            {
                stack.Release0();
            }

            // src: PDB 1.10.155 (class, base); the members after the base are one gap
            class ValueStack : public VSBase
            {
                unsigned char unknown010[0x10];
            };

            typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ValueArrayDH;

            // src: PDB 1.10.155 (class, the enumeration ValTarget and its enumerators)
            class SlotInfo
            {
            public:
                enum ValTarget
                {
                    valGet = 0,
                    valExecute = 1
                };
            };

            class VMFile;
            class Multiname;

            namespace Abc
            {
                // src: PDB 1.10.155 (enumeration and enumerators)
                enum MultinameKind
                {
                    MN_QName = 0,
                    MN_QNameA = 8,
                    MN_RTQName = 1,
                    MN_RTQNameA = 9,
                    MN_RTQNameL = 5,
                    MN_RTQNameLA = 13,
                    MN_Multiname = 2,
                    MN_MultinameA = 10,
                    MN_MultinameL = 6,
                    MN_MultinameLA = 14,
                    MN_Typename = 0x10,
                    MN_Invalid = 0x20
                };
            }

            extern const TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;   // fl::TypeErrorTI (src: PDB 1.10.155)
            extern const TypeInfo Scaleform_GFx_AS3_fl_ReferenceErrorTI;   // fl::ReferenceErrorTI (src: PDB 1.10.155)

            // src: PDB 1.10.155 (class, members OpStack and HandleException, the ErrorID enumeration and its enumerators,
            // the nested class Error with ID, Message and its constructor, IsException, ThrowReferenceError,
            // ThrowTypeError, ThrowErrorInternal, Execute, ExecuteInternalUnsafe, exec_callsupervoid); the members between
            // are gaps
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    eCallNotFoundError = 1070
                };

                class Error
                {
                public:
                    Error(VM::ErrorID, VM&);

                private:
                    VM::ErrorID ID;
                    ASString Message;
                };

                bool IsException() const { return HandleException; }

                void ThrowReferenceError(const Error& e);
                void ThrowTypeError(const Error& e);

                void exec_callsupervoid(VMFile& file, const Traits& ot, const Abc::Multiname& mn, unsigned long arg_count);

                unsigned char unknown000[0x40];
                ValueStack OpStack;
                unsigned char unknown060[0x48];
                bool HandleException;
                unsigned char unknown0a9[0x227];

            private:
                // the result of the call goes onto the stack unless it is discarded (the library forces it inline)
                __forceinline void Execute(const Value& callee, const Value& receiver, unsigned count, const Value* values, bool dropResult = false)
                {
                    Value returned = Value::GetUndefined();

                    ExecuteInternalUnsafe(callee, receiver, returned, count, values, !dropResult);
                }

                void ThrowErrorInternal(const Error&, const TypeInfo&);
                void ExecuteInternalUnsafe(const Value&, const Value&, Value&, unsigned int, const Value*, bool);
            };

            // src: PC_PDB_2019 0x1420d87d0 (function name)
            // @f4-second-body 0x1420d87d0
            // A reference error thrown
            void VM::ThrowReferenceError(const Error& e)
            {
                ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_ReferenceErrorTI);
            }

            // src: PDB 1.10.155 (function name)
            // @f4-second-body 0x1420d8800
            // A type error thrown
            void VM::ThrowTypeError(const Error& e)
            {
                ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_TypeErrorTI);
            }

            // src: PDB 1.10.155 (class, base, member VMRef, GetVM); the members after it are one gap
            class VMFile : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return VMRef; }

                VM& VMRef;
                unsigned char unknown030[0x68];
            };

            // src: PDB 1.10.155 (class, members Kind, Obj and Name, the constructor from a file's multiname)
            class Multiname
            {
            public:
                Multiname(VMFile&, const Abc::Multiname&);

            private:
                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            CheckResult GetSuperProperty(VM&, const Traits*, Value&, const Value&, const Multiname&, SlotInfo::ValTarget);

            // src: PDB 1.10.155 (class, members VMRef and OpStack, the constructor, CheckObject, GetVM, GetOpStack, Read)
            class StackReader
            {
            public:
                StackReader(VM& owner)
                    : VMRef(owner)
                    , OpStack(owner.OpStack)
                {
                }

                // a null or undefined object throws a type error
                void CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                        GetVM().ThrowTypeError(VM::Error(
                            v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError,
                            GetVM()));
                }

            protected:
                VM& GetVM() const { return VMRef; }
                ValueStack& GetOpStack() { return OpStack; }

                void Read(Multiname&);

            private:
                VM& VMRef;
                ValueStack& OpStack;
            };

            // src: PDB 1.10.155 (struct, base, members ArgNum, FixedArr and CallArgs, the constructor, GetCallArgs)
            struct ReadArgs : public StackReader
            {
                ReadArgs(VM&, unsigned long);

                // the arguments: the fixed array for up to eight, else the heap array
                const Value* GetCallArgs() const
                {
                    if (ArgNum <= eFixedArrSize)
                        return FixedArr;
                    else
                        return CallArgs.GetDataPtr();
                }

            private:
                enum { eFixedArrSize = 8 };

                const unsigned ArgNum;
                Value FixedArr[eFixedArrSize];
                ValueArrayDH CallArgs;
            };

            // src: PDB 1.10.155 (struct, base, member ArgMN, the constructor)
            struct ReadArgsMn : public ReadArgs
            {
                ReadArgsMn(VMFile& source, unsigned long count, const Abc::Multiname& abcName)
                    : ReadArgs(source.GetVM(), count)
                    , ArgMN(source, abcName)
                {
                    Read(ArgMN);
                }

                Multiname ArgMN;
            };

            // src: PDB 1.10.155 (struct, base, member ArgObject, the constructor)
            struct ReadArgsMnObject : public ReadArgsMn
            {
                ReadArgsMnObject(VMFile& file, unsigned long arg_count, const Abc::Multiname& mn)
                    : ReadArgsMn(file, arg_count, mn)
                    , ArgObject(GetOpStack())
                {
                    CheckObject(ArgObject);
                }

                const Value ArgObject;
            };

            // src: PC_PDB_2019 0x1420e0780 (function name, parameter and local names)
            // written after the Scaleform GFx 4.3 source
            void VM::exec_callsupervoid(VMFile& file, const Traits& ot, const Abc::Multiname& mn, unsigned long arg_count)
            {
                ReadArgsMnObject args(file, arg_count, mn);

                if (IsException())
                    return;

                Value value;
                if (!GetSuperProperty(*this, &ot, value, args.ArgObject, args.ArgMN, SlotInfo::valExecute))
                    return ThrowReferenceError(VM::Error(VM::eCallNotFoundError, *this));

                // the result is discarded
                Execute(value, args.ArgObject, arg_count, args.GetCallArgs(), true);
            }
        }
    }
}

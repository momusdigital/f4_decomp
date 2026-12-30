#include "f4_common.h"
#include <xmmintrin.h>
#include <new>

// src: PC_PDB_2019 0x1420de4d0 (function name, parameter names, the locals prop, args and func)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member StatId, the constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int stat, const char*, unsigned int) : StatId(stat) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its first slots)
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

    template <class Picked>
    class Pickable;

    namespace SIMD
    {
        namespace SSE
        {
            // src: PDB 1.10.155 (class, Prefetch, PrefetchObj)
            class InstructionSet
            {
            public:
                // One cache line at the address plus the offset, brought into the second-level cache
                static void Prefetch(const void* where, int lineOffset)
                {
                    _mm_prefetch(static_cast<const char*>(where) + lineOffset, _MM_HINT_T1);
                }

                // Every 32-byte line of the object, the last one first (objects up to eight lines)
                template <class Item>
                static void PrefetchObj(const Item* object)
                {
                    switch ((sizeof(Item) - 1) / 32)
                    {
                    default:
                    case 7:
                        Prefetch(object, 7 * 32);
                    case 6:
                        Prefetch(object, 6 * 32);
                    case 5:
                        Prefetch(object, 5 * 32);
                    case 4:
                        Prefetch(object, 4 * 32);
                    case 3:
                        Prefetch(object, 3 * 32);
                    case 2:
                        Prefetch(object, 2 * 32);
                    case 1:
                        Prefetch(object, 1 * 32);
                    case 0:
                        Prefetch(object, 0);
                    }
                }
            };
        }

        // src: PDB 1.10.155 (the default instruction set)
        typedef SSE::InstructionSet IS;
    }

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

    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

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
            class Multiname;
            class VMFile;
            class VTable;
            struct TypeInfo;

            namespace Abc
            {
                class Multiname;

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

            class VSBase;
            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
            // count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
            // the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
                friend class RefCountCollector<Id>;
                friend class ASRefCountCollector;
                friend class Value;
                friend class STPtr;
                template <class Pointee>
                friend class SPtr;
                template <class Pointee>
                friend class APtr;
                template <class Picked>
                friend class Scaleform::Pickable;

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

            private:
                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const;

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
                    public:
                        unsigned char unknown028[0x40];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject, the destructor, Release); a pointer with its low bit
            // set holds no reference
            template <class Pointee>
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
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                Pointee* pObject;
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

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck, operator bool,
            // operator!)
            class CheckResult
            {
            public:
                CheckResult(bool succeeded) : Result(succeeded) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}
                operator bool() const { return Result; }
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, GetUndefined,
            // the kind enumerators, GetKind, IsNull, IsString, IsUndefined, IsNullOrUndefined, IsObject, IsPrimitive,
            // IsRefCounted, IsWeakRef, AssignUnsafe, SetKind, SetWeakRef, AddRef, AddRefString, AddRefObject,
            // AddRefClosure, AddRefInternal, AddRefWeakRef, Release, ReleaseInternal, ReleaseWeakRef)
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

                __forceinline Value() : Flags(0), Bonus() {}

                __forceinline Value(const Value& source)
                    : Flags(source.Flags)
                    , Bonus(source.Bonus)
                    , value(source.value)
                {
                    source.AddRef();
                }
                // the top value of the stack, taken off it
                Value(VSBase& stack);
                ~Value() { Release(); }

                static const Value& GetUndefined();

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                // null: an object or string kind with no object or string behind it
                bool IsNull() const
                {
                    const KindType kind = GetKind();
                    return (IsObject(kind) || IsString(kind)) && value.VS._1.VObj == 0;
                }

                static bool IsString(const KindType kind) { return kind == kString; }

                static bool IsUndefined(const KindType kind) { return kind == kUndefined; }
                bool IsUndefined() const { return IsUndefined(GetKind()); }

                bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }

                // the object kinds: the kinds after the namespace and before the thunk closure
                static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }

                // the primitive kinds: every kind before the thunk, and the string
                static bool IsPrimitive(const KindType kind) { return (kind < kThunk || kind == kString); }
                bool IsPrimitive() const { return IsPrimitive(GetKind()); }

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void AssignUnsafe(const Value& other);
                void AssignUnsafe(Object* v);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors from nothing and
                // from an object)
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
                    VU(Object* object) { VS._1.VObj = object; }

                    double VNumber;
                    VStruct VS;
                };

                __forceinline void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kind); }

                __forceinline void SetWeakRef(bool on) { Flags = (Flags & ~0x200) | (-static_cast<long>(on) & 0x200); }

                __forceinline void AddRefString() const { value.VS._1.VStr->AddRef(); }
                void AddRefObject() const;
                void AddRefClosure() const;
                void AddRefInternal() const;
                void ReleaseInternal();

                void AddRefWeakRef() const;
                void ReleaseWeakRef();

                __forceinline void AddRef() const
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            AddRefWeakRef();
                        else
                            AddRefInternal();
                    }
                }

                __forceinline void Release()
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

            // src: PDB 1.10.155 (class, the value target enumeration and its enumerators, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                enum ValTarget
                {
                    valGet = 0,
                    valExecute = 1
                };

                CheckResult GetSlotValueUnsafe(VM&, Value&, const Value&, const VTable* = 0, ValTarget = valGet) const;
            };

            // src: PDB 1.10.155 (class, base); the members after it are one gap
            class Object : public GASRefCountBase
            {
                unsigned char unknown028[0x18];
            };

            // The object a value holds, with a reference taken
            // src: PC_PDB_2019 0x14207db20 (function name)
            inline void Value::AddRefObject() const
            {
                if (value.VS._1.VObj)
                    value.VS._1.VObj->AddRef();
            }

            // The object of a closure value, with a reference taken
            // src: PC_PDB_2019 0x14207dac0 (function name)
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

            // src: PC_PDB_2019 0x14207db50 (function name)
            // @f4-second-body 0x14207db50
            // One more reference on the weak proxy
            void Value::AddRefWeakRef() const
            {
                Bonus.pWeakProxy->AddRef();
            }

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy let go and the value cleared to undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PC_PDB_2019 0x1420ae1d0 (function name)
            // @f4-second-body 0x1420ae1d0
            // written after the Scaleform GFx 4.3 source
            const Value& Value::GetUndefined()
            {
                static Value v;

                return v;
            }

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

            // src: PDB 1.10.155 (class, base, member VMRef, GetVM); the members after it are one gap
            class VMFile : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return VMRef; }

                VM& VMRef;
                unsigned char unknown030[0x68];
            };

            // src: PDB 1.10.155 (class, members pSI / pValue / pObject, SlotIndex and This, the default constructor,
            // operator bool, IsFound, IsAsValue, IsAsObject, GetAsValue, GetAsObject, GetSlotValueUnsafe); a pointer with the
            // low bit set is a value, with the next bit set an object
            class PropRef
            {
            public:
                PropRef() : pSI(0), SlotIndex(0) {}

                operator bool() const { return IsFound(); }

                bool IsFound() const
                {
                    return !(This.IsUndefined() || (IsAsValue() && GetAsValue() == 0) || (IsAsObject() && GetAsObject() == 0));
                }

                bool IsAsValue() const { return (reinterpret_cast<UPInt>(pValue) & kValueTag) != 0; }
                bool IsAsObject() const { return (reinterpret_cast<UPInt>(pValue) & kObjectTag) != 0; }

                Value* GetAsValue() const { return reinterpret_cast<Value*>(reinterpret_cast<UPInt>(pValue) & ~kValueTag); }
                Object* GetAsObject() const { return reinterpret_cast<Object*>(reinterpret_cast<UPInt>(pValue) & ~kObjectTag); }

                CheckResult GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt = SlotInfo::valGet) const;

            private:
                enum
                {
                    kSlotTag = 0,
                    kValueTag = 1U,
                    kObjectTag = 2U
                };

                union
                {
                    const SlotInfo* pSI;
                    Value* pValue;
                    Object* pObject;
                };

                UPInt SlotIndex;
                Value This;
            };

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

            // src: PDB 1.10.155 (class, base, member Flags, IsDynamic); the members before and after Flags are one gap
            // each; the dynamic flag is 2 (a literal, the PDB lacks the enumerator)
            class Traits : public GASRefCountBase
            {
            public:
                bool IsDynamic() const { return (Flags & 2) != 0; }

            private:
                unsigned char unknown028[0x48];
                mutable SPInt Flags;
                unsigned char unknown078[0x50];
            };

            // src: PDB 1.10.155 (enumeration and enumerators)
            enum FindPropAttr
            {
                FindGet = 0,
                FindSet = 1,
                FindCall = 2
            };

            void FindObjProperty(PropRef&, VM&, const Value&, const Multiname&, FindPropAttr = FindGet);

            extern const TypeInfo Scaleform_GFx_AS3_fl_ReferenceErrorTI;   // fl::ReferenceErrorTI (src: PDB 1.10.155)
            extern const TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;   // fl::TypeErrorTI (src: PDB 1.10.155)

            // src: PDB 1.10.155 (class, members OpStack and HandleException, the ErrorID enumeration and its enumerators,
            // the nested class Error with ID, Message and its constructor, IsException, ThrowReferenceError,
            // ThrowTypeError, GetValueTraits, exec_callproperty, ThrowErrorInternal, Execute, ExecuteInternalUnsafe); the
            // members between are gaps
            class VM
            {
            public:
                enum ErrorID
                {
                    eCallOfNonFunctionError = 1006,
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    ePropertyNotFoundError = 1069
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
                void ThrowTypeError(const Error& error);

                Traits& GetValueTraits(const Value&) const;

                void exec_callproperty(VMFile& file, const Abc::Multiname& mn, unsigned long arg_count);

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

            // src: PC_PDB_2019 0x142081400 (function name, parameter name)
            // @f4-second-body 0x142081400
            // written after the Scaleform GFx 4.3 source
            // The other value copied into this one, which holds nothing yet, with a reference taken
            void Value::AssignUnsafe(const Value& other)
            {
                if (&other != this)
                {
                    SIMD::IS::PrefetchObj(&other);
                    memcpy(this, &other, sizeof(Value));
                    AddRef();
                }
            }

            // src: PC_PDB_2019 0x142081560 (function name, parameter name)
            // @f4-second-body 0x142081560
            // written after the Scaleform GFx 4.3 source
            // The object taken as this value's object, with a reference taken (the value holds nothing yet)
            void Value::AssignUnsafe(Object* v)
            {
                SetKind(kObject);
                value = v;
                if (v)
                    v->AddRef();
            }

            // src: PC_PDB_2019 0x1420ac830 (function name, parameter names)
            // @f4-second-body 0x1420ac830
            // written after the Scaleform GFx 4.3 source
            // The value of the property found: the slot asked, or the value or the object the reference holds copied
            CheckResult PropRef::GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt) const
            {
                bool succeeded = true;

                switch (reinterpret_cast<UPInt>(pValue) & 3U)
                {
                case kSlotTag:
                    succeeded = pSI->GetSlotValueUnsafe(vm, value, This, 0, vtt);
                    break;
                case kValueTag:
                    value.AssignUnsafe(*GetAsValue());
                    break;
                case kObjectTag:
                    value.AssignUnsafe(GetAsObject());
                    break;
                default:
                    break;
                }

                return succeeded;
            }

            // src: PC_PDB_2019 0x1420d87d0 (function name, parameter name)
            // @f4-second-body 0x1420d87d0
            // A reference error thrown
            void VM::ThrowReferenceError(const Error& e)
            {
                ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_ReferenceErrorTI);
            }

            // src: PDB 1.10.155 (function name)
            // @f4-second-body 0x1420d8800
            // A type error thrown
            void VM::ThrowTypeError(const Error& error)
            {
                ThrowErrorInternal(error, Scaleform_GFx_AS3_fl_TypeErrorTI);
            }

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
                void CheckObject(const Value& subject) const
                {
                    if (subject.IsNullOrUndefined())
                        GetVM().ThrowTypeError(VM::Error(
                            subject.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError,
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

                // the arguments: the fixed array for up to eight, else the heap array (the library forces it inline)
                __forceinline const Value* GetCallArgs() const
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
                // the library forces this constructor inline
                __forceinline ReadArgsMn(VMFile& source, unsigned long count, const Abc::Multiname& abcName)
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
                // the library forces this constructor inline
                __forceinline ReadArgsMnObject(VMFile& source, unsigned long count, const Abc::Multiname& abcName)
                    : ReadArgsMn(source, count, abcName)
                    , ArgObject(GetOpStack())
                {
                    CheckObject(ArgObject);
                }

                const Value ArgObject;
            };

            // src: PC_PDB_2019 0x1420de4d0 (function name, parameter names, the locals prop, args and func)
            // written after the Scaleform GFx 4.3 source
            // callproperty: the arguments and the object taken off the stack, the property found on the object and called
            // with the object as this
            void VM::exec_callproperty(VMFile& file, const Abc::Multiname& mn, unsigned long arg_count)
            {
                ReadArgsMnObject args(file, arg_count, mn);

                if (IsException())
                    return;

                PropRef prop;

                FindObjProperty(prop, *this, args.ArgObject, args.ArgMN, FindCall);

                if (prop)
                {
                    Value func;

                    if (!prop.GetSlotValueUnsafe(*this, func, SlotInfo::valExecute))
                        return;

                    // a null or undefined property cannot be called
                    if (func.IsNullOrUndefined())
                    {
                        return ThrowTypeError(VM::Error(VM::eCallOfNonFunctionError, *this));
                    }

                    Execute(func, args.ArgObject, arg_count, args.GetCallArgs());
                }
                else
                {
                    // no such property: a type error on a dynamic object or a primitive, else a reference error
                    if (GetValueTraits(args.ArgObject).IsDynamic() || args.ArgObject.IsPrimitive())
                    {
                        ThrowTypeError(VM::Error(VM::eCallOfNonFunctionError, *this));
                        return;
                    }
                    else
                    {
                        return ThrowReferenceError(VM::Error(VM::ePropertyNotFoundError, *this));
                    }
                }
            }
        }
    }
}

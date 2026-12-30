#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>

// src: PC_PDB_2019 0x142087eb0 (function name, parameter names, the locals buffer and v)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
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
        virtual void* Alloc(size_t, const void*) = 0;
        virtual void* Alloc(size_t, size_t, const void*) = 0;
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
        static void operator delete(void* block) { Memory::Free(block); }
    };

    // src: PDB 1.10.155 (structs AtomicOpsRawBase, AtomicOpsRaw_4ByteImpl, AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>,
    // AtomicOpsRaw<4> and the class template AtomicOps with its ExchangeAdd_NoSync); the raw layers are the library's
    // atomic back ends, written with the intrinsic at the lowest level
    struct AtomicOpsRawBase
    {
    };

    struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
    {
        static long ExchangeAdd_NoSync(volatile long* target, long delta) { return _InterlockedExchangeAdd(target, delta); }
    };

    template <class Impl>
    struct AtomicOpsRaw_DefImpl : public Impl
    {
    };

    template <int Width>
    struct AtomicOpsRaw;

    template <>
    struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
    {
    };

    template <class T>
    class AtomicOps
    {
    public:
        typedef AtomicOpsRaw<sizeof(T)> Raw;

        union ValueAndRaw
        {
            T asValue;
            long asRaw;
        };

        static T ExchangeAdd_NoSync(volatile T* target, T delta)
        {
            ValueAndRaw amount;

            amount.asValue = delta;
            amount.asRaw = Raw::ExchangeAdd_NoSync(target, amount.asRaw);
            return amount.asValue;
        }
    };

    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                if (AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1 == 0)
                    Memory::Free(this);
            }

            unsigned __int64 GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFULL; }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        String();
        String(const String& other);
        ~String() { GetData()->Release(); }

        // the two low bits of the pointer word carry the heap type (a literal, the PDB lacks the enumerator)
        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3)); }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }
        const char* ToCStr() const { return GetData()->Data; }

        struct InitStruct
        {
            virtual ~InitStruct();
            virtual void InitString(char* pBuffer, unsigned __int64 size) const = 0;
        };

    private:
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class, members pData, Size, BufferSize, GrowSize, LengthIsSize and pHeap, AppendString, the
    // operators += of a String and of a C string)
    class StringBuffer
    {
    public:
        void AppendString(const char* putf8str, __int64 utf8StrSz = -1);

        void operator+=(const String& text) { AppendString(text.ToCStr(), text.GetSize()); }
        void operator+=(const char* text) { AppendString(text); }

        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (class, base InitStruct, the nested Sink with its DataType and SinkDataType, the constructor from a
    // sink, the destructor, Parse, FormatD1, FinishFormatD, GetStrSize, the member StrSize); the members between are gaps
    class MsgFormat : private String::InitStruct
    {
    public:
        class Sink
        {
        public:
            enum DataType
            {
                tStr = 0,
                tStrBuffer = 1,
                tDataPtr = 2
            };

            union SinkDataType
            {
                SinkDataType(String& text) : pStr(&text) {}

                String* pStr;
                StringBuffer* pStrBuffer;
                unsigned char unknown000[0x10];
            };

            Sink(String& text) : Type(tStr), SinkData(text) {}

            DataType Type;
            SinkDataType SinkData;
        };

        MsgFormat(const Sink& r);
        virtual ~MsgFormat();
        virtual void InitString(char* pBuffer, unsigned __int64 size) const;

        void Parse(const char* fmt);

        template <class T>
        void FormatD1(const T& arg);

        void FinishFormatD();

        unsigned __int64 GetStrSize() const { return StrSize; }

    private:
        unsigned char unknown008[0x8];
        unsigned __int64 StrSize;
        unsigned char unknown018[0x3e0];
    };

    // The formatter's one-argument Format and the AsString of a value, as the library's formatter header defines them
    // (templates outside the class): the value is formatted by the pattern "{0}" into a new String
    // src: PC_PDB_2019 0x142052150 and 0x1420521e0 (function name; the kept copies of the long and unsigned long instances)
    template <typename T>
    inline unsigned __int64 Format(const MsgFormat::Sink& out, const char* pattern, const T& arg)
    {
        MsgFormat formatter(out);

        formatter.Parse(pattern);
        formatter.FormatD1(arg);
        formatter.FinishFormatD();
        return formatter.GetStrSize();
    }

    // src: PC_PDB_2019 0x1420516c0 and 0x142051760 (function name; the kept copies of the long and unsigned long instances)
    template <typename T>
    String AsString(const T& number)
    {
        String text;

        Format(text, "{0}", number);
        return text;
    }

    namespace SIMD
    {
        namespace SSE
        {
            // src: PDB 1.10.155 (class, Prefetch, PrefetchObj)
            class InstructionSet
            {
            public:
                // One cache line at the address plus the offset, brought into the second-level cache
                static void Prefetch(const void* address, int byteOffset)
                {
                    _mm_prefetch(static_cast<const char*>(address) + byteOffset, _MM_HINT_T1);
                }

                // Every 32-byte line of the object, the last one first (objects up to eight lines)
                template <class T>
                static void PrefetchObj(const T* obj)
                {
                    switch ((sizeof(T) - 1) / 32)
                    {
                    default:
                    case 7:
                        Prefetch(obj, 7 * 32);
                    case 6:
                        Prefetch(obj, 6 * 32);
                    case 5:
                        Prefetch(obj, 5 * 32);
                    case 4:
                        Prefetch(obj, 4 * 32);
                    case 3:
                        Prefetch(obj, 3 * 32);
                    case 2:
                        Prefetch(obj, 2 * 32);
                    case 1:
                        Prefetch(obj, 1 * 32);
                    case 0:
                        Prefetch(obj, 0);
                    }
                }
            };
        }

        // src: PDB 1.10.155 (the default instruction set)
        typedef SSE::InstructionSet IS;
    }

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

        class ASString;

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetNullStringNode() { return &NullStringNode; }
            ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long flags);

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode, ToCStr, GetManager, IsNull, GetSize)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            const char* ToCStr() const { return pNode->pData; }
            ASStringManager* GetManager() const { return pNode->pManager; }
            bool IsNull() const;
            unsigned int GetSize() const { return pNode->Size; }

        };

        // src: PC_PDB_2019 0x1420b4550 (function name; kept copy)
        // the library defines it after the class
        inline bool ASConstString::IsNull() const
        {
            return pNode == GetManager()->GetNullStringNode();
        }

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
        // GetBuiltin)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASStringManager* GetStringManager() const { return pStringManager; }

            const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin type) const { return Builtins[type]; }

            // a built-in node holder read as the string it holds
            const ASString& GetBuiltin(Builtin type) const
            {
                return reinterpret_cast<const ASString&>(GetBuiltinNodeHolder(type));
            }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        class Value;

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;
            class StringManager;
            class Multiname;
            class AbsoluteIndex;

            template <int Id>
            class RefCountCollector;

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;
                }
            }

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
            // count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
            // the PDB lacks the enumerators); the collector links before it are one gap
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
                unsigned Decrement() const { return (--RefCount) & 0x3fffffu; }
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
                    // src: PDB 1.10.155 (class, base, member Uri, GetUri); the members before it are gaps
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }

                        unsigned char unknown028[0x10];
                        ASString Uri;
                        unsigned char unknown040[0x28];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
            // the assignment from a pointer, GetPtr, operator*, the conversion to a pointer, AddRef, Release); a pointer
            // with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* object);

                SPtr& operator=(T* object) { return SetPtr(object); }

                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }
                operator T*() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = (reinterpret_cast<unsigned __int64>(pObject) - 1);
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

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck, operator bool, operator!)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}
                operator bool() const { return Result; }
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, the Hint enumeration, GetKind, IsString, IsObject, IsPrimitive, GetObjectA, AsString, operator=, Assign,
            // AssignUnsafe, the
            // weak-reference and kind helpers, AddRef, AddRefString, AddRefObject, AddRefClosure, AddRefInternal,
            // AddRefWeakRef, Release, ReleaseInternal, ReleaseWeakRef, SetKind, SetWeakRef)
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
                Value(const ASString& v);
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType k) { return k == kString; }
                bool IsString() const { return IsString(GetKind()); }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                ASString AsString() const { return ASString(value); }
                const Instances::fl::Namespace& AsNamespace() const { return *value.VS._1.VNs; }

                // null for an object or a string value that holds no pointer
                bool IsNull() const
                {
                    const KindType k = GetKind();

                    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
                }

                enum Hint
                {
                    hintNone = 0,
                    hintNumber = 1,
                    hintString = 2
                };

                static bool IsPrimitive(const KindType k) { return k < kThunk || k == kString; }
                bool IsPrimitive() const { return IsPrimitive(GetKind()); }

                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                void Assign(const ASString& v);
                void Assign(const Value& other);

                // a number over a value that holds no reference
                void SetNumberUnsafe(double v)
                {
                    SetKind(kNumber);
                    value = VU(v);
                }

                // a number over any value, the held reference let go
                void SetNumber(double v)
                {
                    Release();
                    SetKind(kNumber);
                    value = VU(v);
                }

                // Can throw exceptions: false when a script method of the object threw
                CheckResult Convert2PrimitiveValueUnsafe(ASStringManager& sm, Value& result, Hint hint) const;

                // Can throw exceptions: false when a script method of the object threw
                CheckResult Convert2String(StringBuffer& result) const;

                long AsInt() const { return value.VS._1.VInt; }
                unsigned long AsUInt() const { return value.VS._1.VUInt; }

                // a string node over a value that holds no reference; a null node or the null string gives a null object
                void AssignUnsafe(ASStringNode* node);
                void AssignUnsafe(const Value& other);

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors)
                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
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
                    VU(ASStringNode* v) { VS._1.VStr = v; }
                    VU(double v) : VNumber(v) {}

                    operator ASStringNode*() const { return VS._1.VStr; }

                    double VNumber;
                    VStruct VS;
                };

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
                void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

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

            // src: PDB 1.10.155 (enumeration and the enumerators of the date, qualified-name, XML and XML list types)
            enum BuiltinTraitsType
            {
                Traits_Date = 8,
                Traits_QName = 12,
                Traits_XML = 13,
                Traits_XMLList = 14
            };

            // src: PDB 1.10.155 (class, base, members Flags, TraitsType and pVM, GetTraitsType, IsInstanceTraits, GetVM);
            // the members between are gaps; the class-traits flag is bit 5 (a literal, the PDB lacks the enumerator)
            class Traits : public GASRefCountBase
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }
                bool IsInstanceTraits() const { return (Flags & 0x20) == 0; }
                VM& GetVM() const { return *pVM; }

                unsigned char unknown028[0x48];
                mutable __int64 Flags;
                BuiltinTraitsType TraitsType;
                unsigned char unknown07c[4];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // src: PDB 1.10.155 (class, base, member pTraits, the virtual slots 3 to 10, GetTraits, GetVM,
            // GetStringManager, GetDefaultValueUnsafe); the members after pTraits are one gap
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname&, const Value&);
                virtual CheckResult GetProperty(const Multiname&, Value&);
                virtual void GetDynamicProperty(AbsoluteIndex, Value&);
                virtual bool HasProperty(const Multiname&, bool);
                virtual void GetDescendants(Instances::fl::XMLList&, const Multiname&);
                virtual CheckResult DeleteProperty(const Multiname&);
                virtual void Call(const Value&, Value&, unsigned int, const Value* const);
                virtual CheckResult ExecutePropertyUnsafe(const Multiname&, Value&, unsigned int, const Value*);

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const;

                CheckResult GetDefaultValueUnsafe(Value& result, Value::Hint hint);

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                }
            }

            // The object a value holds, with a reference taken
            inline void Value::AddRefObject() const
            {
                if (value.VS._1.VObj)
                    value.VS._1.VObj->AddRef();
            }

            // The object of a closure value, with a reference taken
            inline void Value::AddRefClosure() const
            {
                if (value.VS._2.VObj)
                    value.VS._2.VObj->AddRef();
            }

            // src: PC_PDB_2019 0x142065bd0 (function name, parameter name)
            // @f4-second-body 0x142065bd0
            // A string value: a null string gives a null object, else the node's reference is taken
            // written after the Scaleform GFx 4.3 source
            Value::Value(const ASString& v)
                : Flags(kString)
                , value(v.GetNode())
            {
                if (v.IsNull())
                {
                    value = static_cast<ASStringNode*>(0);
                    SetKind(kObject);
                }
                else
                    AddRefString();
            }

            namespace Abc
            {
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

            // src: PDB 1.10.155 (enumeration and the enumerators of the built-in strings "toString" and "valueOf")
            enum BuiltinType
            {
                AS3Builtin_toString = 24,
                AS3Builtin_valueOf = 25
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, members StringManagerRef and PublicNamespace, GetStringManager,
            // GetPublicNamespace); the members between are gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x190];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                unsigned char unknown1b0[0x120];
            };

            // The string manager of the object's VM
            inline StringManager& Object::GetStringManager() const
            {
                return GetVM().GetStringManager();
            }

            // src: PC_PDB_2019 0x1420cd380 (function name, parameter types)
            // the number written in its shortest ECMA form into the buffer; the length written
            unsigned __int64 SF_ECMA_dtostr(char* buffer, int bufflen, double val);

            // src: PC_PDB_2019 0x1420814e0 (function name)
            // @f4-second-body 0x1420814e0
            // A string node assigned over a value that holds no reference: the null string node becomes a null object
            void Value::AssignUnsafe(ASStringNode* node)
            {
                value = node;

                if (node)
                {
                    if (ASConstString(node).IsNull())
                    {
                        value = static_cast<ASStringNode*>(0);
                        SetKind(kObject);
                    }
                    else
                    {
                        SetKind(kString);
                        AddRefString();
                    }
                }
                else
                    SetKind(kObject);
            }

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy let go; the value becomes undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PC_PDB_2019 0x1420876e0 (function name, parameter names)
            // @f4-second-body 0x1420876e0
            // The primitive value of a value (ECMA-262 9.1): a primitive is copied, a namespace gives its URI, the thunk kinds
            // give 0, an object is asked for its default value with the hint, and a null one gives 0 for a number hint and
            // the string "null" for the string hint
            CheckResult Value::Convert2PrimitiveValueUnsafe(ASStringManager& sm, Value& result, Hint hint) const
            {
                if (IsPrimitive())
                    result = *this;
                else
                {
                    switch (GetKind())
                    {
                    case kNamespace:
                        result = AsNamespace().GetUri();
                        return true;

                    case kThunk:
                    case kThunkClosure:
                    case kVTableInd:
                    case kVTableIndClosure:
                        result.SetNumber(0.0);
                        return true;

                    default:
                        break;
                    }

                    Object* target = GetObjectA();

                    if (target)
                    {
                        if (!target->GetDefaultValueUnsafe(result, hint))
                            return false;
                    }
                    else
                    {
                        switch (hint)
                        {
                        case hintNone:
                        case hintNumber:
                            result.SetNumberUnsafe(0.0);
                            break;

                        case hintString:
                            result.AssignUnsafe(sm.CreateConstStringNode("null", 4, 0));
                            break;

                        default:
                            break;
                        }
                    }
                }

                return true;
            }

            // src: PC_PDB_2019 0x142087eb0 (function name, parameter names, the locals buffer and v)
            // The value written as text (ECMA-262 9.8): the cheap kinds on the spot, numbers through the number formatter, a
            // string as it is, null as "null", any other value through its primitive form with the string hint. False when a
            // conversion threw
            CheckResult Value::Convert2String(StringBuffer& result) const
            {
                switch (GetKind())
                {
                case kUndefined:
                    result += "undefined";
                    break;
                case kThunk:
                case kThunkClosure:
                case kVTableInd:
                case kVTableIndClosure:
                    result += "function Function() {}";
                    break;
                case kBoolean:
                    result += value.VS._1.VBool ? "true" : "false";
                    break;
                case kInt:
                    result += Scaleform::AsString(AsInt());
                    break;
                case kUInt:
                    result += Scaleform::AsString(AsUInt());
                    break;
                case kNumber:
                    {
                        char buffer[40];

                        result.AppendString(buffer, SF_ECMA_dtostr(buffer, sizeof(buffer), value.VNumber));
                    }
                    break;
                case kNamespace:
                    result += AsNamespace().GetUri().ToCStr();
                    break;
                case kFunction:
                case kClass:
                case kObject:
                case kThunkFunction:
                    if (IsNull())
                        result += "null";
                    else
                    {
                        Value v;

                        if (!Convert2PrimitiveValueUnsafe(*GetObjectA()->GetStringManager().GetStringManager(), v, hintString))
                            return false;

                        if (!v.Convert2String(result))
                            return false;
                    }
                    break;
                case kInstanceTraits:
                case kClassTraits:
                    break;
                case kString:
                    {
                        ASStringNode* stringNode = value.VS._1.VStr;

                        if (stringNode)
                            result.AppendString(stringNode->pData, stringNode->Size);
                        else
                            result += "null";
                    }
                    break;
                default:
                    break;
                }

                return true;
            }
        }
    }
}

#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>

// src: PC_PDB_2019 0x142087920 (function name, parameter names, the locals buffer and v)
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

        // the data pointer's low bits hold the heap type
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        DataDesc* GetData() const
        {
            DataDescUnion word;

            word.pData = pData;
            word.HeapTypeBits = (word.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return word.pData;
        }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }
        const char* ToCStr() const { return GetData()->Data; }

        struct InitStruct
        {
            virtual ~InitStruct();
            virtual void InitString(char*, unsigned __int64) const = 0;
        };

    private:
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    class StringBuffer;

    // src: PDB 1.10.155 (class, base InitStruct, the nested Sink with its DataType and SinkDataType, the constructor from a
    // sink, the destructor, InitString, Parse, FormatD1, FinishFormatD, GetStrSize, the member StrSize); the members between
    // are gaps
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
        virtual void InitString(char*, unsigned __int64) const;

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

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode, GetManager)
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

            ASStringManager* GetManager() const { return pManager; }

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        class ASString;

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, ToCStr, GetManager, IsNull, GetSize)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            const char* ToCStr() const { return pNode->pData; }
            ASStringManager* GetManager() const { return pNode->GetManager(); }
            bool IsNull() const;
            unsigned int GetSize() const { return pNode->Size; }

        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, the
        // assignment from another string, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& src) { AssignNode(src.pNode); }

            // the new node held, the old one let go (the library's own force-inline marker)
            __forceinline void AssignNode(ASStringNode* pnode)
            {
                pnode->AddRef();
                pNode->Release();
                pNode = pnode;
            }
        };

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, CreateString, CreateStringNode,
        // CreateConstStringNode, GetEmptyStringNode, GetNullStringNode)
        class ASStringManager
        {
        public:
            // an interned string of a String's text
            ASString CreateString(const String& str) { return ASString(CreateStringNode(str.ToCStr(), str.GetSize())); }

            ASStringNode* CreateStringNode(const char* pstr, unsigned __int64 length);
            ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags);

            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
            ASStringNode* GetNullStringNode() { return &NullStringNode; }

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];
        };

        // src: PC_PDB_2019 0x1420b4550 (function name; kept copy)
        // The null string is the manager's null node (the library defines it after the manager)
        inline bool ASConstString::IsNull() const
        {
            return pNode == GetManager()->GetNullStringNode();
        }

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, the first three virtual slots); the members after the virtual table
            // pointer are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x20];
            };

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

            // src: PDB 1.10.155 (class template, member pObject, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, operator bool, operator!)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the default constructor, the destructor, the kind
            // enumerators, the Hint enumeration, GetKind, IsString, IsObject, GetObjectA, AsNamespace, IsNull, IsPrimitive,
            // the operators =, Assign, SetNumberUnsafe, SetNumber, Convert2PrimitiveValueUnsafe, Convert2String, AsInt,
            // AsUInt, AssignUnsafe, the unions Extra, V1U, V2U and VU with VU's constructors and conversion operators, the
            // struct VStruct, IsRefCounted, IsWeakRef, SetKind, SetWeakRef, AddRefString, ReleaseInternal, ReleaseWeakRef,
            // Release)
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

                // the library's own force-inline marker
                __forceinline Value() : Flags(kUndefined), Bonus() {}
                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // (the library's own force-inline marker)
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType k) { return k == kString; }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                const Instances::fl::Namespace& AsNamespace() const { return *value.VS._1.VNs; }

                // null for an object or a string value that holds no pointer
                bool IsNull() const
                {
                    const KindType valueKind = GetKind();

                    return (IsObject(valueKind) || IsString(valueKind)) && value.VS._1.VObj == 0;
                }

                enum Hint
                {
                    hintNone = 0,
                    hintNumber = 1,
                    hintString = 2
                };

                static bool IsPrimitive(const KindType k) { return k < kThunk || k == kString; }
                bool IsPrimitive() const { return IsPrimitive(GetKind()); }

                Value& operator=(const ASString& text)
                {
                    Assign(text);
                    return *this;
                }

                Value& operator=(const Value& source)
                {
                    Assign(source);
                    return *this;
                }

                void Assign(const ASString& v);
                void Assign(const Value& other);

                // a number over a value that holds no reference (the library's own force-inline marker)
                __forceinline void SetNumberUnsafe(double v)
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
                CheckResult Convert2String(ASString& result) const;

                long AsInt() const { return value; }
                unsigned long AsUInt() const { return value.operator unsigned long(); }

                // a string node over a value that holds no reference; a null node or the null string gives a null object
                void AssignUnsafe(ASStringNode* node);

                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }

                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                // the library's own force-inline marker
                __forceinline void SetWeakRef(bool weak) { Flags = (Flags & ~0x200) | (-static_cast<long>(weak) & 0x200); }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its constructors and conversion operators)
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
                    VU(ASStringNode* node) { VS._1.VStr = node; }
                    VU(double number) : VNumber(number) {}

                    operator long() const { return VS._1.VInt; }
                    operator unsigned long() const { return VS._1.VUInt; }
                    operator double() const { return VNumber; }
                    operator ASStringNode*() const { return VS._1.VStr; }

                    double VNumber;
                    VStruct VS;
                };

                // the library's own force-inline marker
                __forceinline void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kind); }

                // the library's own force-inline marker
                __forceinline void AddRefString() const { value.VS._1.VStr->AddRef(); }
                void ReleaseInternal();
                void ReleaseWeakRef();

                // the library's own force-inline marker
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

            // src: PDB 1.10.155 (class, base, member pVM, GetVM); the members before and after it are gaps
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                unsigned char unknown028[0x58];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM, GetDefaultValueUnsafe); the members after
            // pTraits are one gap
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                CheckResult GetDefaultValueUnsafe(Value& result, Value::Hint hint);

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (struct)
            struct TypeInfo;

            extern const TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;   // fl::TypeErrorTI (src: PDB 1.10.155)

            // src: PDB 1.10.155 (class, the ErrorID enumeration and its enumerator, the nested class Error with ID, Message
            // and its constructor, ThrowTypeError, ThrowErrorInternal); its members are one gap
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertToPrimitiveError = 1050
                };

                class Error
                {
                public:
                    Error(VM::ErrorID id, VM& vm);

                private:
                    VM::ErrorID ID;
                    ASString Message;
                };

                void ThrowTypeError(const Error& e);

                unsigned char unknown000[0x2d0];

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
            };

            // src: PDB 1.10.155 (function name)
            // @f4-second-body 0x1420d8800
            // The type error is thrown with the type record of the type error
            void VM::ThrowTypeError(const Error& e)
            {
                ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_TypeErrorTI);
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

            // src: PC_PDB_2019 0x142087920 (function name, parameter names, the locals buffer and v)
            // The value written as an interned string (ECMA-262 9.8): the cheap kinds as constant strings, integers through
            // the number formatter, numbers through their shortest form, a string as it is, null as "null", any other value
            // through its primitive form with the string hint. False when a conversion threw
            CheckResult Value::Convert2String(ASString& result) const
            {
                ASStringManager* stringManager = result.GetManager();

                switch (GetKind())
                {
                case kUndefined:
                    result.AssignNode(stringManager->CreateConstStringNode("undefined", 9, 0));
                    break;
                case kThunk:
                case kThunkClosure:
                case kVTableInd:
                case kVTableIndClosure:
                    result.AssignNode(stringManager->CreateConstStringNode("function Function() {}", 22, 0));
                    break;
                case kBoolean:
                    {
                        const bool isTrue = value.VS._1.VBool;

                        result.AssignNode(stringManager->CreateConstStringNode(isTrue ? "true" : "false", isTrue ? 4 : 5, 0));
                    }
                    break;
                case kInt:
                    result = stringManager->CreateString(Scaleform::AsString(AsInt()));
                    break;
                case kUInt:
                    result = stringManager->CreateString(Scaleform::AsString(AsUInt()));
                    break;
                case kNumber:
                    {
                        char buffer[40];

                        result.AssignNode(stringManager->CreateStringNode(buffer, SF_ECMA_dtostr(buffer, sizeof(buffer), value)));
                    }
                    break;
                case kNamespace:
                    result = AsNamespace().GetUri();
                    break;
                case kFunction:
                case kClass:
                case kObject:
                case kThunkFunction:
                    if (IsNull())
                        result.AssignNode(stringManager->CreateConstStringNode("null", 4, 0));
                    else
                    {
                        Value v;

                        if (!Convert2PrimitiveValueUnsafe(*stringManager, v, hintString))
                            return false;

                        if (!v.IsPrimitive())
                        {
                            VM& objectVM = GetObjectA()->GetVM();

                            objectVM.ThrowTypeError(VM::Error(VM::eConvertToPrimitiveError, objectVM));
                            return false;
                        }

                        if (!v.Convert2String(result))
                            return false;
                    }
                    break;
                case kInstanceTraits:
                case kClassTraits:
                    result.AssignNode(stringManager->GetEmptyStringNode());
                    break;
                case kString:
                    if (value.VS._1.VStr)
                        result.AssignNode(value.VS._1.VStr);
                    else
                        result.AssignNode(stringManager->CreateConstStringNode("null", 4, 0));
                    break;
                case kMethodInd:
                    break;
                }

                return true;
            }
        }
    }
}

// Functions of Scaleform/gfx/as3/as3_vm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include <new>
#include <stdlib.h>

// @f4 0x1420516c0  Scaleform/kernel/SF_MsgFormat.h:1768
namespace ns_Scaleform_AsString_long {
extern const char str_0_3[];
namespace Scaleform {
class String {
    void* data;
public:
    String();
    String(const String&);
    ~String();
};
class MsgFormat {
public:
    class Sink {
        int type;
        String* output;
        size_t capacity;
    public:
        Sink(String& string) : type(0), output(&string) {}
    };
    MsgFormat(const Sink&);
    virtual ~MsgFormat();
    void Parse(const char*);
    template<class T> void FormatD1(const T&);
    void FinishFormatD();
    void* output;
    size_t resultSize;
    char formatStorage[0x3e8];
};
// src: PC_PDB_2019 0x1420516c0
template<class T> String AsString(const T& v) {
    String result;
    MsgFormat format(result);
    format.Parse(str_0_3);
    format.FormatD1(v);
    format.FinishFormatD();
    return result;
}
template String AsString<long>(const long&);
}
}   // namespace ns_Scaleform_AsString_long

// @f4 0x142051800  Scaleform/kernel/SF_MsgFormat.h:1768
namespace ns_Scaleform_AsString_double {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

class String
{
public:
    String();

    UPInt HeapTypeBits;
};

// src: PC_PDB_2019 (Scaleform::MsgFormat; layout from its constructor 0x1421b5ae0, only StrSize is read here)
class MsgFormat
{
public:
    // src: PC_PDB_2019 (Scaleform::MsgFormat::Sink, 24 bytes)
    class Sink
    {
    public:
        enum DataType
        {
            tStr,
            tStrDataPtr,
            tDataPtr
        };
        union SinkDataType
        {
            void* pStr;
            struct
            {
                char* pStr;
                UPInt Size;
            } DataPtr;
        };

        Sink(String& str) : Type(tStr) { SinkData.pStr = &str; }

        DataType Type;          // 00
        SinkDataType SinkData;  // 08
    };

    MsgFormat(const Sink& result);
    virtual ~MsgFormat();

    void Parse(const char* fmt);
    template <typename T> void FormatD1(const T& v);
    void FinishFormatD();

    UPInt GetStrSize() const { return StrSize; }

    unsigned short EscapeChar;      // 08 '%'
    unsigned short Flags;           // 0a
    unsigned int ArgRange;          // 0c
    UPInt StrSize;                  // 10
    UPInt FirstArgNum;              // 18
    UPInt NonPosParamNum;           // 20
    Sink Result;                    // 28
    UPInt Records[0x34];            // 40 parsed format records
    char Buffer[0x208];             // 1e0 inline string storage
    char* pBuffer;                  // 3e8
    UPInt BufferSize;               // 3f0
};


// "{0}"
extern const char str_0_3[];

template <typename T> String AsString(const T& v);

// src: PC_PDB_2019 0x142051800
template <> String AsString<double>(const double& v)
{
    String result;
    MsgFormat parsed(result);
    parsed.Parse(str_0_3);
    parsed.FormatD1(v);
    parsed.FinishFormatD();
    return result;
}

}  // namespace Scaleform
}   // namespace ns_Scaleform_AsString_double

// @f4 0x1420520c0  Scaleform/kernel/SF_MsgFormat.h:1237
namespace ns_Scaleform_Format_int {
struct Sink;
struct MsgFormat;

void Scaleform_MsgFormat_ctor(MsgFormat* self, const Sink& sink);
void Scaleform_MsgFormat_dtor(MsgFormat* self);
void Scaleform_MsgFormat_Parse(MsgFormat* self, const char* format);
void Scaleform_MsgFormat_FormatD1_int(MsgFormat* self, const int& value);
void Scaleform_MsgFormat_FinishFormatD(MsgFormat* self);

// Message formatter working in its own on-stack storage.
struct MsgFormat
{
    MsgFormat(const Sink& sink) { Scaleform_MsgFormat_ctor(this, sink); }
    ~MsgFormat() { Scaleform_MsgFormat_dtor(this); }

    void* vtable;
    uint64_t unk08;
    uint64_t length;
    char storage[0x3e8];
};

// Formats one integer argument into the sink and returns the length of the text produced.
uint64_t Scaleform_Format_int(const Sink& result, const char* fmt, const int& v1)
{
    MsgFormat parsed_format(result);
    Scaleform_MsgFormat_Parse(&parsed_format, fmt);
    Scaleform_MsgFormat_FormatD1_int(&parsed_format, v1);
    Scaleform_MsgFormat_FinishFormatD(&parsed_format);
    return parsed_format.length;
}
}   // namespace ns_Scaleform_Format_int

// @f4 0x142052300  Scaleform/kernel/SF_MsgFormat.h:1237
namespace ns_Scaleform_Format_char {
// src: PC_PDB_2019 0x142052300
namespace Scaleform {

class MsgFormat
{
public:
    class Sink
    {
    public:
        int Type;
        void* SinkData[2];
    };
    MsgFormat(const Sink& r);
    virtual ~MsgFormat();
    void Parse(const char* fmt);
    void FinishFormatD();
    template <typename T> void FormatD1(const T& v);
    unsigned __int64 GetStrSize() const { return StrSize; }

    void* pad0;
    unsigned __int64 StrSize;
    char pad[0x3e8];
};

template <typename T1>
unsigned __int64 Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1)
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}

template unsigned __int64 Format<const char*>(const MsgFormat::Sink& result, const char* fmt, const char* const& v1);

}
}   // namespace ns_Scaleform_Format_char

// @f4 0x142052390  Scaleform/kernel/SF_MsgFormat.h:1272
namespace ns_Scaleform_Format_Scaleform_StringDataPtr_char {
// src: PC_PDB_2019 0x142052390
namespace Scaleform {

class StringDataPtr { public: const char* pStr; unsigned __int64 Size; };

class MsgFormat
{
public:
    class Sink
    {
    public:
        int Type;
        void* SinkData[2];
    };
    MsgFormat(const Sink& r);
    virtual ~MsgFormat();
    void Parse(const char* fmt);
    void FinishFormatD();
    template <typename T> void FormatD1(const T& v);
    unsigned __int64 GetStrSize() const { return StrSize; }

    void* pad0;
    unsigned __int64 StrSize;
    char pad[0x3e8];
};

template <typename T1>
unsigned __int64 Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1)
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}

template <typename T1, typename T2>
unsigned __int64 Format(const MsgFormat::Sink& result, const char* fmt, const T1& v1, const T2& v2)
{
    MsgFormat parsed_format(result);
    parsed_format.Parse(fmt);
    parsed_format.FormatD1(v1);
    parsed_format.FormatD1(v2);
    parsed_format.FinishFormatD();
    return parsed_format.GetStrSize();
}

template unsigned __int64 Format<StringDataPtr, const char*>(const MsgFormat::Sink& result, const char* fmt, const StringDataPtr& v1, const char* const& v2);

}
}   // namespace ns_Scaleform_Format_Scaleform_StringDataPtr_char

// @f4 0x142072630  Scaleform/gfx/as3/as3_aotc2.cpp:25
namespace ns_Scaleform_operator_shl_int {
namespace Scaleform
{

class String
{
public:
    const char* pData;
    int64_t     length;
};

class StringBuffer
{
public:
    void AppendString(const char* pstr, int64_t length);
};

extern void* Scaleform_String_InitStruct_vftable;

class Formatter
{
public:
    virtual ~Formatter();
    virtual void Convert();

private:
    void* reserved0;
    void* reserved8;
};

class LongFormatter : public Formatter
{
public:
    LongFormatter(int value);
    virtual void Convert();

    void* vtable;
    char  text[0x40];

    void GetResult(String* result);
};

} // namespace Scaleform

void* Scaleform_operator_shl_int(Scaleform::StringBuffer* sb, int v)
{
    Scaleform::LongFormatter fmt(v);
    fmt.Convert();

    Scaleform::String r;
    fmt.GetResult(&r);

    sb->AppendString(r.pData, r.length);
    fmt.vtable = &Scaleform::Scaleform_String_InitStruct_vftable;
    return sb;
}
}   // namespace ns_Scaleform_operator_shl_int

// @f4 0x142080860  Scaleform/gfx/as3/as3_asstring.cpp:105
namespace ns_Scaleform_GFx_AS3_AsString_Value {
// src: PC_PDB_2019 0x142080860 (function name, parameter names, the locals r and result)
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

    // src: PDB 1.10.155 (function name): the C string length through the runtime's strlen
    inline unsigned __int64 SFstrlen(const char* text)
    {
        return strlen(text);
    }

    // src: PDB 1.10.155 (class, struct DataDesc with Release, GetLengthFlagBit and GetSize, the member union, the
    // constructors, the destructor, GetData, the conversion to a C string, ToCStr, GetSize, the struct InitStruct, the
    // heap type enumeration)
    class String
    {
    protected:
        struct DataDesc
        {
            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                    Memory::Free(this);
            }

            // the length flag is the top bit of the size (a literal shift, the PDB lacks the enumerator)
            static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
            unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        // the data pointer's low bits hold the heap type
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };

        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        // the descriptor with the heap type bits cleared
        DataDesc* GetData() const
        {
            DataDescUnion word;

            word.pData = pData;
            word.HeapTypeBits = (word.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return word.pData;
        }

    public:
        struct InitStruct
        {
            virtual ~InitStruct();
            virtual void InitString(char*, unsigned __int64) const = 0;
        };

        String();
        String(const char* first, const char* second, const char* third = 0);
        ~String() { GetData()->Release(); }

        operator const char*() const { return GetData()->Data; }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }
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

        MsgFormat(const Sink& out);
        virtual ~MsgFormat();
        virtual void InitString(char*, unsigned __int64) const;

        void Parse(const char* pattern);

        template <class Datum>
        void FormatD1(const Datum& arg);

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
    template <typename Datum>
    inline unsigned __int64 Format(const MsgFormat::Sink& out, const char* pattern, const Datum& arg)
    {
        MsgFormat formatter(out);

        formatter.Parse(pattern);
        formatter.FormatD1(arg);
        formatter.FinishFormatD();
        return formatter.GetStrSize();
    }

    // src: PC_PDB_2019 0x1420516c0 and 0x142051760 (function name; the kept copies of the long and unsigned long instances)
    template <typename Number>
    String AsString(const Number& number)
    {
        String text;

        Format(text, "{0}", number);
        return text;
    }

    // src: PDB 1.10.155 (function name): a C string followed by a String's text, as the library's header defines it
    inline String operator+(const char* head, const String& tail)
    {
        return String(head, tail);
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

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, IsEmpty)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            bool IsEmpty() const { return pNode->Size == 0; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, the three
        // Append overloads, the two += and the two + operators)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& source) : ASConstString(source.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void Append(const char* text, unsigned __int64 length);
            void Append(const char* text) { Append(text, strlen(text)); }
            void Append(const ASString& tail);

            void operator+=(const char* text) { Append(text); }
            void operator+=(const ASString& tail) { Append(tail); }
            ASString operator+(const char* text) const;
            ASString operator+(const ASString& tail) const;
        };

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, CreateEmptyString, CreateString,
        // CreateConstString, CreateStringNode, CreateConstStringNode, GetEmptyStringNode)
        class ASStringManager
        {
            friend class ASString;

            unsigned char unknown000[0x40];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
            unsigned char unknown090[0x10];

        public:
            // the shared empty string
            ASString CreateEmptyString() { return ASString(GetEmptyStringNode()); }

            // an interned string of a String's text
            ASString CreateString(const String& text) { return ASString(CreateStringNode(text.ToCStr(), text.GetSize())); }

            // an interned string over constant text the manager does not copy
            ASString CreateConstString(const char* text) { return ASString(CreateConstStringNode(text, SFstrlen(text), 0)); }

            ASStringNode* CreateStringNode(const char* text, unsigned __int64 length);
            ASStringNode* CreateConstStringNode(const char* text, unsigned __int64 length, unsigned long stringFlags);

            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
        // GetBuiltin, CreateConstString, CreateString, CreateEmptyString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;

        public:
            const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin kind) const { return Builtins[kind]; }

            // a builtin's holder read as the string it holds
            const ASString& GetBuiltin(Builtin kind) const { return (const ASString&)GetBuiltinNodeHolder(kind); }

            ASString CreateConstString(const char* text) const { return pStringManager->CreateConstString(text); }
            ASString CreateString(const String& text) const { return pStringManager->CreateString(text); }
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class VM;
            class WeakProxy;

            namespace Abc
            {
                // src: PDB 1.10.155 (enumeration and its enumerators)
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public = 0,
                    NS_Protected = 1,
                    NS_StaticProtected = 2,
                    NS_Private = 3,
                    NS_Explicit = 4,
                    NS_PackageInternal = 5
                };
            }

            // src: PDB 1.10.155 (enumeration and the enumerators used here)
            enum BuiltinType
            {
                AS3Builtin_empty_ = 0,
                AS3Builtin_undefined = 1,
                AS3Builtin_null = 2
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, the first three virtual slots); the members after the virtual table pointer
            // are one gap
            template <int Id>
            class RefCountBaseGC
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

            // src: PDB 1.10.155 (class, base, the virtual slots IsGlobal and GetName); its members are one gap
            class Traits : public GASRefCountBase
            {
            public:
                virtual bool IsGlobal() const;
                virtual ASString GetName() const = 0;

            private:
                unsigned char unknown028[0xa0];
            };

            // src: PDB 1.10.155 (class template, member pObject, operator*)
            template <class Pointee>
            class SPtr
            {
            public:
                Pointee& operator*() const { return *pObject; }

                Pointee* pObject;
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits); the members after pTraits are one gap
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, the members Kind, IsInterface, VMRef and Uri, GetUri, GetKind); the
                    // members after Uri are one gap
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;

                        VM& VMRef;
                        ASString Uri;
                        unsigned char unknown040[0x28];
                    };
                }
            }

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& source) : Result(source.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the kind enumerators, GetKind, GetObjectA,
            // AsNamespace, GetVTableInd, Convert2String, the unions Extra, V1U, V2U and VU with VU's conversion operators,
            // the struct VStruct)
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

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                // (the library's own force-inline marker)
                __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                const Instances::fl::Namespace& AsNamespace() const { return *value; }
                long GetVTableInd() const { return value; }

                // Can throw exceptions: false when a script method of the object threw
                CheckResult Convert2String(ASString& result) const;

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its conversion operators)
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
                    operator long() const { return VS._1.VInt; }
                    operator Instances::fl::Namespace*() const { return VS._1.VNs; }

                    double VNumber;
                    VStruct VS;
                };

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (AS3::AsString of a namespace kind: the kind's name; no shared-map name)
            const char* AsString(const Abc::NamespaceKind kind);

            // src: PC_PDB_2019 0x142080860 (function name, parameter names, the locals r and result)
            // The text of a value for messages: the primitive kinds through the value's own string conversion, the
            // internal kinds as fixed words, an object or a class as its traits' name in brackets (a null one as "null"),
            // a namespace as its kind's name followed by its URI
            ASString AsString(const Value& value, StringManager& sm)
            {
                switch (value.GetKind())
                {
                case Value::kUndefined:
                case Value::kBoolean:
                case Value::kInt:
                case Value::kUInt:
                case Value::kNumber:
                case Value::kString:
                    {
                        ASString r = sm.CreateEmptyString();
                        value.Convert2String(r).DoNotCheck();
                        return r;
                    }
                case Value::kThunk:
                    return sm.CreateConstString("thunk");
                case Value::kThunkFunction:
                    return sm.CreateConstString("thunk function");
                case Value::kVTableInd:
                    return sm.CreateString("VTable ind: " + Scaleform::AsString(value.GetVTableInd()));
                case Value::kVTableIndClosure:
                    return sm.CreateConstString("VTableIndClosure");
                case Value::kFunction:
                    return sm.CreateConstString("function Function() {}");
                case Value::kObject:
                    if (value.GetObjectA())
                        return sm.CreateConstString("[object ") + value.GetObjectA()->GetTraits().GetName() + "]";
                    else
                        return sm.GetBuiltin(AS3Builtin_null);
                case Value::kClass:
                    if (value.GetObjectA())
                        return sm.CreateConstString("[class ") + value.GetObjectA()->GetTraits().GetName() + "]";
                    else
                        return sm.GetBuiltin(AS3Builtin_null);
                case Value::kNamespace:
                    {
                        const Instances::fl::Namespace& space = value.AsNamespace();
                        ASString result = sm.CreateConstString(AsString(space.GetKind()));

                        if (!space.GetUri().IsEmpty())
                        {
                            result += " ";
                            result += space.GetUri();
                        }
                        return result;
                    }
                case Value::kThunkClosure:
                    return sm.CreateConstString("ThunkClosure");
                default:
                    break;
                }

                return sm.CreateEmptyString();
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AsString_Value

// @f4 0x1420ba0e0  Scaleform/gfx/as3/as3_avmtextfield.cpp:269
namespace ns_Scaleform_GFx_AS3_AvmTextField_OnEditorInsertingText {
// src: PC_PDB_2019 0x1420ba0e0 (function name, parameter names, the locals evt and params)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the reference count of the host's non-thread-safe objects)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

    protected:
        mutable int RefCount;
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
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (class template, members pObject and Owner, the member access)
    template <class T>
    class AutoPtr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
        bool Owner;
    };

    class String;

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetNullStringNode() { return &NullStringNode; }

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

        // src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->pManager; }
            bool IsNull() const;
        };

        // src: PDB 1.10.155 (class, base)
        class ASString : public ASConstString
        {
        };

        // src: PC_PDB_2019 0x1420b4550 (function name; kept copy)
        // The null string is the manager's null node (the library defines it after the manager)
        inline bool ASConstString::IsNull() const
        {
            return pNode == GetManager()->GetNullStringNode();
        }

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, GetBuiltinNodeHolder,
        // GetBuiltin)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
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

        class EventId;

        // src: PDB 1.10.155 (classes, bases, the member pASRoot)
        class ASMovieRootBase
        {
        public:
            virtual ~ASMovieRootBase();
        };

        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            unsigned char unknown010[0x10];
            ASMovieRootBase* pASRoot;
        };

        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (class, the focus-moved enumeration)
        enum FocusMovedType
        {
            GFx_FocusMovedByMouse = 1,
            GFx_FocusMovedByKeyboard = 2,
            GFx_FocusMovedByAS = 3
        };

        // src: PDB 1.10.155 (class, base, the focus-event enumeration)
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FocusEventType
            {
                KillFocus = 0,
                SetFocus = 1
            };
        };

        // src: PDB 1.10.155 (class, the link-event enumeration)
        class TextField : public InteractiveObject
        {
        public:
            enum LinkEvent
            {
                Link_press = 0,
                Link_release = 1,
                Link_rollover = 2,
                Link_rollout = 3
            };
        };

        namespace Text
        {
            class StyleManager;
        }

        class AvmSpriteBase;
        class AvmButtonBase;
        class AvmTextFieldBase;
        class AvmDisplayObjContainerBase;
        class AvmInteractiveObjBase;

        // src: PDB 1.10.155 (class, the first twelve slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
            virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
            virtual AvmButtonBase* ToAvmButttonBase() = 0;
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
            virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
            virtual const char* GetAbsolutePath(String*) const = 0;
            virtual bool HasEventHandler(const EventId&) const = 0;
            virtual bool OnEvent(const EventId&) = 0;
            virtual void OnEventLoad() = 0;
            virtual void OnEventUnload() = 0;
            virtual bool OnUnloading(bool) = 0;
        };

        // src: PDB 1.10.155 (class, base, the next ten slots)
        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        public:
            virtual bool ActsAsButton() const = 0;
            virtual unsigned int GetCursorType() const = 0;
            virtual void CloneInternalData(const InteractiveObject*) = 0;
            virtual void CopyPhysicalProperties(const InteractiveObject*) = 0;
            virtual void OnFocus(InteractiveObject::FocusEventType, InteractiveObject*, unsigned int, FocusMovedType) = 0;
            virtual void OnGettingKeyboardFocus(unsigned int, FocusMovedType) = 0;
            virtual bool OnKeyEvent(const EventId&, int*) = 0;
            virtual bool OnLosingKeyboardFocus(InteractiveObject*, unsigned int, FocusMovedType) = 0;
            virtual bool IsFocusEnabled(FocusMovedType) const = 0;
            virtual bool IsTabable() const = 0;
        };

        // src: PDB 1.10.155 (class, base, the next eleven slots)
        class AvmTextFieldBase : public AvmInteractiveObjBase
        {
        public:
            virtual const Text::StyleManager* GetStyleSheet() const = 0;
            virtual bool HasStyleSheet() const = 0;
            virtual void NotifyChanged() = 0;
            virtual void OnLinkEventEx(TextField::LinkEvent, unsigned int, unsigned int);
            virtual bool OnMouseEvent(const EventId&) = 0;
            virtual bool OnCharEvent(wchar_t, unsigned int) = 0;
            virtual void OnScroll() = 0;
            virtual bool OnEditorInsertingText(unsigned __int64, unsigned __int64, const wchar_t*, unsigned int) = 0;
            virtual bool OnEditorRemovingText(unsigned __int64, unsigned __int64, unsigned int) = 0;
            virtual bool UpdateTextFromVariable() = 0;
            virtual void UpdateVariable() = 0;
        };

        // src: PDB 1.10.155 (class, vfptr)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal);
            // the reference count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is
            // 0x400000 (literals, the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                enum States
                {
                    State_InUse,
                    State_InCycle,
                    State_Garbage,
                    State_Root,
                    State_Removed,
                    State_TempInUse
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
                unsigned Decrement() const { return --RefCount & 0x3fffffu; }
                void ReleaseInternal() const;
                void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (Release); defined after its class, as the library's header does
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

            // src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer, the conversion to a
            // pointer, the constructor and destructor); a pointer with its low bit set holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& operator=(T* newObject)
                {
                    return SetPtr(newObject);
                }

                T* operator->() const { return pObject; }
                operator T*() const { return pObject; }

                SPtr& SetPtr(T* newPtr)
                {
                    if (newPtr != pObject)
                    {
                        if (newPtr)
                            newPtr->AddRef();
                        Release();
                        pObject = newPtr;
                    }
                    return *this;
                }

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

            class Value;

            // src: PDB 1.10.155 (class, base, Construct, the other slots of the property access left unnamed by offset; the
            // members after the reference count are one gap)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual void unknown040();
                virtual void unknown048();
                virtual void unknown050();
                virtual void unknown058();
                virtual void Construct(Value&, unsigned int, const Value*, bool) = 0;
                virtual void unknown068();
                virtual void unknown070();
                virtual void unknown078();
                virtual void unknown080();
                virtual void unknown088();
                virtual void unknown090();
                virtual void unknown098();

                unsigned char unknown028_[0x18];
            };

            // src: PDB 1.10.155 (class, base)
            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, members Type, CurrentTarget, Target and Phase)
                    class Event : public fl::Object
                    {
                    public:
                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                    };

                    // src: PDB 1.10.155 (class, base, member Text, SetText)
                    class TextEvent : public Event
                    {
                    public:
                        void SetText(const wchar_t* ptext);

                        ASString Text;
                    };

                    // src: PDB 1.10.155 (class, members, WillTrigger, Dispatch)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool WillTrigger(const ASString& type, bool useCapture) const;
                        bool Dispatch(Event* evtObj, GFx::DisplayObject* dispObject);

                        unsigned char unknown040[0x18];
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (class, base, members controllerIdx and buttonIdx)
                    class TextEventEx : public fl_events::TextEvent
                    {
                    public:
                        unsigned long controllerIdx;
                        unsigned long buttonIdx;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (classes, bases)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        unsigned char unknown058[0x18];
                    };
                }
            }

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

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, GetKind, the release helpers)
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

                Value() : Flags(0) {}
                Value(bool flag) : Flags(kBoolean), value(flag) {}
                Value(const ASString& v);

                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType valueKind) { return valueKind == kString; }
                bool IsString() const { return IsString(GetKind()); }
                static bool IsObject(const KindType valueKind) { return valueKind > kNamespace && valueKind < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }
                static bool IsUndefined(const KindType valueKind) { return valueKind == kUndefined; }
                bool IsUndefined() const { return IsUndefined(GetKind()); }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS._1.VObj == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObjectA() const { return value.VS._1.VObj; }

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
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(bool flag) { VBool = flag; }
                    VU(ASStringNode* node) { VS._1.VStr = node; }

                    operator ASStringNode*() const { return VS._1.VStr; }

                    bool VBool;
                    double VNumber;
                    VStruct VS;
                };

            public:
                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType valueKind) { return valueKind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void SetKind(KindType newKind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(newKind); }
                void SetWeakRef(bool isWeak) { Flags = (Flags & ~0x200) | (-static_cast<long>(isWeak) & 0x200); }

                void AddRefString() const { value.VS._1.VStr->AddRef(); }

                void ReleaseWeakRef();

                void ReleaseInternal();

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

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy the value holds let go; the value becomes undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PDB 1.10.155 (class, members HandleException and ExceptionObj, IsException, IgnoreException; the members
            // between are gaps)
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                void IgnoreException() { HandleException = false; }

                unsigned char unknown000[0xa8];
                bool HandleException;
                unsigned char unknown0a9[0x227];
            };

            // src: PDB 1.10.155 (class, base, members TextEventClass, TextEventExClass and ExtensionsEnabled,
            // ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);

            public:
                unsigned char unknown2d0[0x78];
                SPtr<Class> TextEventClass;
                SPtr<Class> TextEventExClass;
                unsigned char unknown358[0x68];
                bool ExtensionsEnabled;
                unsigned char unknown3c1[7];
            };

            // src: PC_PDB_2019 0x1420dbef0 (function name, parameter names, the local v)
            // @f4-second-body 0x1420dbef0
            bool ASVM::_constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv)
            {
                Value v;
                classObj->Construct(v, argc, argv, true);

                if (!IsException() && !v.IsNullOrUndefined())
                {
                    pobj = v.GetObjectA();
                    return true;
                }

                pobj = 0;

                if (IsException())
                    IgnoreException();

                return false;
            }

            // src: PDB 1.10.155 (enumeration and the enumerator the lookup uses)
            enum BuiltinType
            {
                AS3Builtin_textInput = 62
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetBuiltinsMgr; the members between are gaps)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                const StringManager& GetBuiltinsMgr() const { return BuiltinsMgr; }

                unsigned char unknown008[0x40];
                AutoPtr<ASVM> pAVM;
                unsigned char unknown058[0x108];
                StringManager BuiltinsMgr;
            };

            // src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
            // Flags, GetAS3Root, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                MovieRoot* GetAS3Root() const;

                // the script object of the display object; a pointer with its low bit set is read without it
                Instances::fl_display::DisplayObject* GetAS3Obj() const;

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                GFx::DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PC_PDB_2019 0x1420a0940 (function name)
            // @f4-second-body 0x1420a0940
            MovieRoot* AvmDisplayObj::GetAS3Root() const
            {
                return static_cast<MovieRoot*>(pDispObj->pASRoot);
            }

            // src: PDB 1.10.155 (GetAS3Obj); the library declares it force-inlined and defines it after the class,
            // written as the plain keyword
            __forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
            {
                union
                {
                    unsigned __int64 bits;
                    Instances::fl_display::DisplayObject* ptr;
                } holder;

                holder.ptr = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.pObject;

                if (holder.bits & 1)
                    holder.bits -= 1;

                return holder.ptr;
            }

            // src: PDB 1.10.155 (class, base)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            public:
                unsigned char unknown038[0x10];
            };

            // src: PDB 1.10.155 (class, bases)
            class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
            {
            public:
                virtual bool OnEditorInsertingText(unsigned __int64 pos, unsigned __int64 len, const wchar_t* wstr, unsigned int controllerIdx);
            };

            // src: PC_PDB_2019 0x1420ba0e0 (function name, parameter names, the locals evt and params)
            // written after the Scaleform GFx 4.3 source
            bool AvmTextField::OnEditorInsertingText(unsigned __int64 pos, unsigned __int64 len, const wchar_t* wstr, unsigned int controllerIdx)
            {
                bool dispatched = true;
                MovieRoot* movieRoot = GetAS3Root();
                Instances::fl_display::DisplayObject* scriptObj = GetAS3Obj();

                if (scriptObj)
                {
                    const ASString& eventName = movieRoot->GetBuiltinsMgr().GetBuiltin(AS3Builtin_textInput);

                    if (scriptObj->WillTrigger(eventName, false) || scriptObj->WillTrigger(eventName, true))
                    {
                        SPtr<Instances::fl_events::TextEvent> evt;
                        Value params[3] = { Value(eventName), Value(true), Value(true) };

                        ASVM* avm = GetAS3Root()->pAVM.pObject;
                        avm->ConstructInstance(evt, avm->ExtensionsEnabled ? avm->TextEventExClass : avm->TextEventClass, 3, params);

                        evt->Target = scriptObj;
                        evt->SetText(wstr);

                        if (avm->ExtensionsEnabled)
                            static_cast<Instances::fl_gfx::TextEventEx*>(evt.pObject)->controllerIdx = controllerIdx;

                        dispatched = scriptObj->Dispatch(evt, pDispObj);
                    }
                }

                return dispatched;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_OnEditorInsertingText

// @f4 0x1420bc060  Scaleform/gfx/as3/as3_avmtextfield.cpp:153
namespace ns_Scaleform_GFx_AS3_AvmTextField_OnLinkEventEx {
// src: PC_PDB_2019 0x1420bc060 (function name, parameter names, the locals ptextFmt, evtEx and params)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the reference count of the host's non-thread-safe objects)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (class, the reference count with its virtual destructor)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

    protected:
        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, base, AddRef, Release)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Subject, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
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
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (class template, members pObject and Owner, GetPtr)
    template <class Owned>
    class AutoPtr
    {
    public:
        Owned* GetPtr() const { return pObject; }

        Owned* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (class template, member pObject, the member access)
    template <class Held>
    class Ptr
    {
    protected:
        Held* pObject;

    public:
        __forceinline Held* operator->() const { return pObject; }
    };

    template <class Picked>
    class Pickable;

    // src: PDB 1.10.155 (class, struct DataDesc, the member union, GetData, the conversion to a C string, GetLength,
    // the heap type enumeration)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        operator const char*() const { return GetData()->Data; }
        unsigned __int64 GetLength() const;

    private:
        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        // the descriptor with the heap type bits cleared
        DataDesc* GetData() const
        {
            DataDescUnion plain;
            plain.pData = pData;
            plain.HeapTypeBits = (plain.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return plain.pData;
        }

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class, base)
    class StringDH : public String
    {
    private:
        unsigned __int64 unknown008;
    };

    namespace Render
    {
        namespace Text
        {
            class ParagraphFormat;

            // src: PDB 1.10.155 (class, members Url and PresentMask, GetUrl, IsUrlSet); the bit of the URL in the present
            // mask is 0x100 (a literal, the PDB lacks the enumerator)
            class TextFormat
            {
            public:
                const String& GetUrl() const { return Url; }
                bool IsUrlSet() const { return (PresentMask & 0x100) != 0 && Url.GetLength() != 0; }

            private:
                unsigned char unknown000[0x20];
                StringDH Url;
                unsigned char unknown030[0x1a];
                unsigned short PresentMask;
                unsigned char unknown04c[4];
            };

            // src: PDB 1.10.155 (class, member RTFlags, GetTextAndParagraphFormat)
            class StyledText
            {
            public:
                bool GetTextAndParagraphFormat(const TextFormat** format, const ParagraphFormat** paragraph, unsigned __int64 index);

            private:
                unsigned char unknown000[0x40];
                unsigned char RTFlags;
                unsigned char unknown041[7];
            };

            // src: PDB 1.10.155 (class, nested class DocumentText, member pDocument, GetTextAndParagraphFormat)
            class DocView
            {
            public:
                class DocumentText : public StyledText
                {
                    unsigned char unknown048[8];
                };

                bool GetTextAndParagraphFormat(const TextFormat** format, const ParagraphFormat** paragraph, unsigned __int64 index)
                {
                    return pDocument->GetTextAndParagraphFormat(format, paragraph, index);
                }

            private:
                unsigned char unknown000[0x10];
                Ptr<DocumentText> pDocument;
            };
        }
    }

    namespace GFx
    {
        class ASStringManager;
        class ASString;
        class MovieImpl;

        // src: PDB 1.10.155 (struct, members, GetManager, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            ASStringManager* GetManager() const { return pManager; }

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

        // src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->GetManager(); }
            bool IsNull() const;
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, the
        // assignment, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& source) : ASConstString(source.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& source)
            {
                AssignNode(source.pNode);
            }

            __forceinline void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode, CreateStringNode,
        // CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* text);
            ASString CreateString(const char* text)
            {
                return ASString(CreateStringNode(text));
            }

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

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* text) const { return pStringManager->CreateString(text); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        class EventId;

        // src: PDB 1.10.155 (class, base, member pMovieImpl, the first five slots, CheckAvm); the members after it are
        // one gap
        class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
        {
        public:
            virtual ~ASMovieRootBase();
            virtual void SetMovie(MovieImpl*);
            virtual void AdvanceFrame(bool) = 0;
            virtual void ChangeMouseCursorType(unsigned int, unsigned int) = 0;
            virtual bool CheckAvm() = 0;

        protected:
            MovieImpl* pMovieImpl;
            unsigned char unknown018[0x10];
        };

        // src: PDB 1.10.155 (class, base, member pASRoot)
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            unsigned char unknown010[0x10];
            ASMovieRootBase* pASRoot;
        };

        // src: PDB 1.10.155 (class, base, GetASMovieRoot)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }
        };

        // src: PDB 1.10.155 (class, the focus-moved enumeration)
        enum FocusMovedType
        {
            GFx_FocusMovedByMouse = 1,
            GFx_FocusMovedByKeyboard = 2,
            GFx_FocusMovedByAS = 3
        };

        // src: PDB 1.10.155 (class, base, the focus-event enumeration)
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FocusEventType
            {
                KillFocus = 0,
                SetFocus = 1
            };

        };

        // src: PDB 1.10.155 (class, base, members pDocument and Flags, the link-event enumeration,
        // GetTextAndParagraphFormat); the members around them are gaps
        class TextField : public InteractiveObject
        {
        public:
            enum LinkEvent
            {
                Link_press = 0,
                Link_release = 1,
                Link_rollover = 2,
                Link_rollout = 3
            };

            bool GetTextAndParagraphFormat(const Render::Text::TextFormat** format, const Render::Text::ParagraphFormat** paragraph, unsigned __int64 index)
            {
                return pDocument->GetTextAndParagraphFormat(format, paragraph, index);
            }

        private:
            unsigned char unknown028[0xb8];
            Ptr<Render::Text::DocView> pDocument;
            unsigned char unknown0e8[0x14];
            unsigned long Flags;
            unsigned char unknown100[0x48];
        };

        namespace Text
        {
            class StyleManager;
        }

        class AvmSpriteBase;
        class AvmButtonBase;
        class AvmTextFieldBase;
        class AvmDisplayObjContainerBase;
        class AvmInteractiveObjBase;

        // src: PDB 1.10.155 (class, the first twelve slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
            virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
            virtual AvmButtonBase* ToAvmButttonBase() = 0;
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
            virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
            virtual const char* GetAbsolutePath(String*) const = 0;
            virtual bool HasEventHandler(const EventId&) const = 0;
            virtual bool OnEvent(const EventId&) = 0;
            virtual void OnEventLoad() = 0;
            virtual void OnEventUnload() = 0;
            virtual bool OnUnloading(bool) = 0;
        };

        // src: PDB 1.10.155 (class, base, the next ten slots)
        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        public:
            virtual bool ActsAsButton() const = 0;
            virtual unsigned int GetCursorType() const = 0;
            virtual void CloneInternalData(const InteractiveObject*) = 0;
            virtual void CopyPhysicalProperties(const InteractiveObject*) = 0;
            virtual void OnFocus(InteractiveObject::FocusEventType, InteractiveObject*, unsigned int, FocusMovedType) = 0;
            virtual void OnGettingKeyboardFocus(unsigned int, FocusMovedType) = 0;
            virtual bool OnKeyEvent(const EventId&, int*) = 0;
            virtual bool OnLosingKeyboardFocus(InteractiveObject*, unsigned int, FocusMovedType) = 0;
            virtual bool IsFocusEnabled(FocusMovedType) const = 0;
            virtual bool IsTabable() const = 0;
        };

        // src: PDB 1.10.155 (class, base, the next eleven slots)
        class AvmTextFieldBase : public AvmInteractiveObjBase
        {
        public:
            virtual const Text::StyleManager* GetStyleSheet() const = 0;
            virtual bool HasStyleSheet() const = 0;
            virtual void NotifyChanged() = 0;
            virtual void OnLinkEventEx(TextField::LinkEvent, unsigned int, unsigned int);
            virtual bool OnMouseEvent(const EventId&) = 0;
            virtual bool OnCharEvent(wchar_t, unsigned int) = 0;
            virtual void OnScroll() = 0;
            virtual bool OnEditorInsertingText(unsigned __int64, unsigned __int64, const wchar_t*, unsigned int) = 0;
            virtual bool OnEditorRemovingText(unsigned __int64, unsigned __int64, unsigned int) = 0;
            virtual bool UpdateTextFromVariable() = 0;
            virtual void UpdateVariable() = 0;
        };

        // src: PDB 1.10.155 (class, vfptr)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;
            class Value;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
            // the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap; the access and friend lines are the library's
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

            private:
                enum States
                {
                    State_InUse,
                    State_InCycle,
                    State_Garbage,
                    State_Root,
                    State_Removed,
                    State_TempInUse
                };

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return --RefCount & 0x3fffffu; }

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
                void ReleaseInternal() const;

            protected:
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
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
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

            // src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer, the conversion to a
            // pointer, GetPtr, the constructor and destructor); a pointer with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& operator=(Pointee* newObject)
                {
                    return SetPtr(newObject);
                }

                Pointee* operator->() const { return pObject; }
                operator Pointee*() const { return pObject; }
                Pointee* GetPtr() const { return pObject; }

                SPtr& SetPtr(Pointee* newPtr)
                {
                    if (newPtr != pObject)
                    {
                        if (newPtr)
                            newPtr->AddRef();
                        Release();
                        pObject = newPtr;
                    }
                    return *this;
                }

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

            class Value;

            // src: PDB 1.10.155 (class, base, Construct, the other slots of the property access left unnamed by offset; the
            // members after the reference count are one gap)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual void unknown040();
                virtual void unknown048();
                virtual void unknown050();
                virtual void unknown058();
                virtual void Construct(Value&, unsigned int, const Value*, bool) = 0;
                virtual void unknown068();
                virtual void unknown070();
                virtual void unknown078();
                virtual void unknown080();
                virtual void unknown088();
                virtual void unknown090();
                virtual void unknown098();

                unsigned char unknown028_[0x18];
            };

            // src: PDB 1.10.155 (class, base)
            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, members Type, CurrentTarget, Target and Phase)
                    class Event : public fl::Object
                    {
                    public:
                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                    };

                    // src: PDB 1.10.155 (class, base, member Text, SetText)
                    class TextEvent : public Event
                    {
                    public:
                        void SetText(const ASString& text) { Text = text; }

                        ASString Text;
                    };

                    // src: PDB 1.10.155 (class, members, WillTrigger, Dispatch)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool WillTrigger(const ASString& eventType, bool capturing) const;
                        bool Dispatch(Event* sent, GFx::DisplayObject* owner);

                        unsigned char unknown040[0x18];
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (class, base, members controllerIdx and buttonIdx, SetControllerIdx, SetButtonIdx)
                    class TextEventEx : public fl_events::TextEvent
                    {
                    public:
                        void SetControllerIdx(unsigned int index) { controllerIdx = index; }
                        void SetButtonIdx(unsigned int index) { buttonIdx = index; }

                        unsigned long controllerIdx;
                        unsigned long buttonIdx;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (classes, bases)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        unsigned char unknown058[0x18];
                    };
                }
            }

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

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, GetKind, the release helpers)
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

                Value() : Flags(0) {}
                Value(bool flag) : Flags(kBoolean), value(flag) {}
                Value(const ASString& v);

                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType valueKind) { return valueKind == kString; }
                bool IsString() const { return IsString(GetKind()); }
                static bool IsObject(const KindType valueKind) { return valueKind > kNamespace && valueKind < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }
                static bool IsUndefined(const KindType valueKind) { return valueKind == kUndefined; }
                bool IsUndefined() const { return IsUndefined(GetKind()); }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS._1.VObj == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObjectA() const { return value.VS._1.VObj; }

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
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(bool flag) { VBool = flag; }
                    VU(ASStringNode* node) { VS._1.VStr = node; }

                    operator ASStringNode*() const { return VS._1.VStr; }

                    bool VBool;
                    double VNumber;
                    VStruct VS;
                };

            public:
                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType valueKind) { return valueKind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void SetKind(KindType newKind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(newKind); }
                void SetWeakRef(bool isWeak) { Flags = (Flags & ~0x200) | (-static_cast<long>(isWeak) & 0x200); }

                void AddRefString() const { value.VS._1.VStr->AddRef(); }

                void ReleaseWeakRef();

                void ReleaseInternal();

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

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy the value holds let go; the value becomes undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PDB 1.10.155 (class, members HandleException and ExceptionObj, IsException, IgnoreException; the members
            // between are gaps)
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                void IgnoreException() { HandleException = false; }

                unsigned char unknown000[0xa8];
                bool HandleException;
                unsigned char unknown0a9[0x227];
            };

            // src: PDB 1.10.155 (class, base, members TextEventClass, TextEventExClass and ExtensionsEnabled,
            // ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class Made>
                bool ConstructInstance(SPtr<Made>& result, Object* maker, unsigned int count, const Value* args)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), maker, count, args);
                }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);

            public:
                unsigned char unknown2d0[0x78];
                SPtr<Class> TextEventClass;
                SPtr<Class> TextEventExClass;
                unsigned char unknown358[0x68];
                bool ExtensionsEnabled;
                unsigned char unknown3c1[7];
            };

            // src: PC_PDB_2019 0x1420dbef0 (function name, parameter names, the local v)
            // @f4-second-body 0x1420dbef0
            bool ASVM::_constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv)
            {
                Value v;
                classObj->Construct(v, argc, argv, true);

                if (!IsException() && !v.IsNullOrUndefined())
                {
                    pobj = v.GetObjectA();
                    return true;
                }

                pobj = 0;

                if (IsException())
                    IgnoreException();

                return false;
            }

            // src: PDB 1.10.155 (enumeration)
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetStringManager, GetAVM; the members between
            // are gaps)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                __forceinline StringManager* GetStringManager() { return &BuiltinsMgr; }
                ASVM* GetAVM() const { return pAVM.GetPtr(); }

            private:
                unsigned char unknown028[0x20];
                AutoPtr<ASVM> pAVM;
                unsigned char unknown058[0x108];
                StringManager BuiltinsMgr;
            };

            // src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
            // Flags, GetDispObj, GetAS3Root, GetAVM, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                GFx::DisplayObject* GetDispObj() const { return pDispObj; }
                MovieRoot* GetAS3Root() const;
                ASVM* GetAVM();

                // the script object of the display object; a pointer with its low bit set is read without it
                Instances::fl_display::DisplayObject* GetAS3Obj() const;

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                GFx::DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PC_PDB_2019 0x1420a0940 (function name)
            // @f4-second-body 0x1420a0940
            MovieRoot* AvmDisplayObj::GetAS3Root() const
            {
                return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot());
            }

            // src: PC_PDB_2019 0x1420a1790 (function name)
            // @f4-second-body 0x1420a1790
            // The movie root checks its virtual machine first; the machine is then read from the root again
            ASVM* AvmDisplayObj::GetAVM()
            {
                GetAS3Root()->CheckAvm();
                return GetAS3Root()->GetAVM();
            }

            // src: PDB 1.10.155 (GetAS3Obj); the library declares it force-inlined and defines it after the class,
            // written as the plain keyword
            __forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
            {
                union
                {
                    unsigned __int64 bits;
                    Instances::fl_display::DisplayObject* ptr;
                } holder;

                holder.ptr = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.pObject;

                if (holder.bits & 1)
                    holder.bits -= 1;

                return holder.ptr;
            }

            // src: PDB 1.10.155 (class, base)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            public:
                unsigned char unknown038[0x10];
            };

            // src: PDB 1.10.155 (class, bases, GetTextField)
            class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
            {
            public:
                __forceinline TextField* GetTextField() const { return static_cast<TextField*>(pDispObj); }

                virtual void OnLinkEventEx(TextField::LinkEvent event, unsigned int pos, unsigned int controllerIndex);
            };

            // src: PC_PDB_2019 0x1420bc060 (function name, parameter names, the locals ptextFmt, evtEx and params)
            // written after the Scaleform GFx 4.3 source
            void AvmTextField::OnLinkEventEx(TextField::LinkEvent event, unsigned int pos, unsigned int controllerIndex)
            {
                if (GetAVM()->ExtensionsEnabled)
                {
                    TextField* textField = GetTextField();
                    const Render::Text::TextFormat* ptextFmt;
                    if (textField->GetTextAndParagraphFormat(&ptextFmt, 0, pos))
                    {
                        if (ptextFmt->IsUrlSet())
                        {
                            const char* address = ptextFmt->GetUrl();

                            // only the roll-over and roll-out of a link fire an event
                            const char* eventText = 0;
                            switch (event)
                            {
                            case TextField::Link_rollover:
                                eventText = "linkMouseOver";
                                break;
                            case TextField::Link_rollout:
                                eventText = "linkMouseOut";
                                break;
                            default:
                                return;
                            }

                            const ASString& linkName = GetAS3Root()->GetStringManager()->CreateString(eventText);
                            Instances::fl_display::DisplayObject* scriptObj = GetAS3Obj();
                            if (scriptObj != 0)
                            {
                                if (scriptObj->WillTrigger(linkName, false) || scriptObj->WillTrigger(linkName, true))
                                {
                                    SPtr<Instances::fl_gfx::TextEventEx> evtEx;
                                    Value params[] = { Value(linkName), Value(true), Value(true) };
                                    ASVM* avm = GetAS3Root()->GetAVM();
                                    avm->ConstructInstance(evtEx, avm->TextEventExClass, 3, params);
                                    evtEx->Target = scriptObj;
                                    evtEx->SetText(GetAS3Root()->GetStringManager()->CreateString(address));
                                    evtEx->SetControllerIdx(controllerIndex);

                                    scriptObj->Dispatch(evtEx, GetDispObj());
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_OnLinkEventEx

// @f4 0x1420bc440  Scaleform/gfx/as3/as3_avmtextfield.cpp:66
namespace ns_Scaleform_GFx_AS3_AvmTextField_OnMouseEvent {
// src: PC_PDB_2019 0x1420bc440 (function name, parameter name, the locals p, ptextFmt, evt and params)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, the reference count of the host's non-thread-safe objects)
    class RefCountNTSImpl
    {
    public:
        virtual ~RefCountNTSImpl();

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (class, the reference count with its virtual destructor)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

    protected:
        volatile int RefCount;
    };

    // src: PDB 1.10.155 (class, base, AddRef, Release)
    class RefCountImpl : public RefCountImplCore
    {
    public:
        void AddRef();
        void Release();
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ParentT, int StatTag>
    class RefCountBaseStatImpl : public ParentT
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class Subject, int StatTag>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
    {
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
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (class template, members pObject and Owner, GetPtr)
    template <class Owned>
    class AutoPtr
    {
    public:
        Owned* GetPtr() const { return pObject; }

        Owned* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (class template, member pObject, the constructor from a reference, the destructor, the member
    // access and the conversion to a pointer)
    template <class Held>
    class Ptr
    {
    protected:
        Held* pObject;

    public:
        __forceinline Ptr(Held& object) : pObject(&object) {}
        __forceinline ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        __forceinline Held* operator->() const { return pObject; }
        __forceinline operator Held*() const { return pObject; }
    };

    class Range;

    template <class Picked>
    class Pickable;

    namespace Alg
    {
        // src: PC_PDB_2019 0x1420b3fd0 (function name; kept copy)
        // The largest index is the "no index" mark (the library's header function)
        inline bool IsMax(unsigned __int64 value) { return value == ~static_cast<unsigned __int64>(0); }
    }

    // src: PDB 1.10.155 (class, struct DataDesc, the member union, GetData, the conversion to a C string, CompareNoCase,
    // the heap type enumeration)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        operator const char*() const { return GetData()->Data; }

        static int CompareNoCase(const char* left, const char* right, __int64 count);

    private:
        typedef union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        } DataDescUnion;

        // the descriptor with the heap type bits cleared
        DataDesc* GetData() const
        {
            DataDescUnion plain;
            plain.pData = pData;
            plain.HeapTypeBits = (plain.HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask));
            return plain.pData;
        }

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class, base)
    class StringDH : public String
    {
    private:
        unsigned __int64 unknown008;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (class template, members x and y, the empty constructor)
        template <class Coord>
        class Point
        {
        public:
            Point() {}

            Coord x;
            Coord y;
        };

        typedef Point<float> PointF;

        namespace Text
        {
            class ParagraphFormat;

            // src: PDB 1.10.155 (class, members Url and PresentMask, GetUrl, IsUrlSet)
            class TextFormat
            {
            public:
                const String& GetUrl() const { return Url; }
                bool IsUrlSet() const;

            private:
                unsigned char unknown000[0x20];
                StringDH Url;
                unsigned char unknown030[0x1a];
                unsigned short PresentMask;
                unsigned char unknown04c[4];
            };

            // src: PDB 1.10.155 (class, member RTFlags, MayHaveUrl, GetTextAndParagraphFormat); the may-have-URL flag is
            // 0x1 (a literal, the PDB lacks the enumerator)
            class StyledText
            {
            public:
                bool GetTextAndParagraphFormat(const TextFormat** format, const ParagraphFormat** paragraph, unsigned __int64 index);
                bool MayHaveUrl() const { return (RTFlags & 0x1) != 0; }

            private:
                unsigned char unknown000[0x40];
                unsigned char RTFlags;
                unsigned char unknown041[7];
            };

            // src: PDB 1.10.155 (class, nested class DocumentText, member pDocument, MayHaveUrl,
            // GetTextAndParagraphFormat, GetCharIndexAtPoint)
            class DocView
            {
            public:
                class DocumentText : public StyledText
                {
                    unsigned char unknown048[8];
                };

                bool MayHaveUrl() const { return pDocument->MayHaveUrl(); }
                bool GetTextAndParagraphFormat(const TextFormat** format, const ParagraphFormat** paragraph, unsigned __int64 index)
                {
                    return pDocument->GetTextAndParagraphFormat(format, paragraph, index);
                }
                unsigned __int64 GetCharIndexAtPoint(float atX, float atY);

            private:
                unsigned char unknown000[0x10];
                Ptr<DocumentText> pDocument;
            };
        }
    }

    // src: PDB 1.10.155 (class, member States)
    class KeyModifiers
    {
    public:
        unsigned char States;
    };

    namespace GFx
    {
        class ASStringManager;
        class ASString;
        class MovieImpl;

        // src: PDB 1.10.155 (struct, members, GetManager, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            ASStringManager* GetManager() const { return pManager; }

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

        // src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->GetManager(); }
            bool IsNull() const;
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor, the
        // assignment, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& source) : ASConstString(source.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& source)
            {
                AssignNode(source.pNode);
            }

            __forceinline void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode, CreateStringNode,
        // CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* text);
            ASString CreateString(const char* text)
            {
                return ASString(CreateStringNode(text));
            }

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

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* text) const { return pStringManager->CreateString(text); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        // src: PDB 1.10.155 (class, members, the event enumerator the function tests); the unions are the PDB's
        class EventId
        {
        public:
            enum IdCode
            {
                Event_Click = 0x100000c
            };

            unsigned long Id;
            unsigned long WcharCode;
            unsigned long KeyCode;
            union
            {
                unsigned char AsciiCode;
                unsigned char ButtonId;
                unsigned int TouchID;
            };
            unsigned char RollOverCnt;
            union
            {
                char ControllerIndex;
                char MouseIndex;
                char KeyboardIndex;
            };
            KeyModifiers KeysState;
            char MouseWheelDelta;
        };

        // src: PDB 1.10.155 (class, base, member SType, the state enumerator the function uses)
        class State : public RefCountBase<State, 2>
        {
        public:
            enum StateType
            {
                State_UrlNavigator = 0x24
            };

        protected:
            StateType SType;
        };

        // src: PDB 1.10.155 (class, base, NavigateToUrl)
        class UrlNavigator : public State
        {
        public:
            virtual void NavigateToUrl(const String&) = 0;
        };

        // src: PDB 1.10.155 (class, empty base)
        class FileTypeConstants
        {
        };

        // src: PDB 1.10.155 (class, base, the first four slots, GetUrlNavigator)
        class StateBag : public FileTypeConstants
        {
        protected:
            virtual StateBag* GetStateBagImpl() const;

        public:
            virtual ~StateBag();
            virtual void SetState(State::StateType, State*);
            virtual State* GetStateAddRef(State::StateType) const;

            inline Ptr<UrlNavigator> GetUrlNavigator() const { return *static_cast<UrlNavigator*>(GetStateAddRef(State::State_UrlNavigator)); }
        };

        // src: PDB 1.10.155 (class, bases)
        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        };

        // src: PDB 1.10.155 (class, base)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (class, base, member pMovieImpl, GetMovieImpl); the members after it are one gap
        class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
        {
        public:
            virtual ~ASMovieRootBase();

            __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }

        protected:
            MovieImpl* pMovieImpl;
            unsigned char unknown018[0x10];
        };

        // src: PDB 1.10.155 (class, base, member pASRoot)
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            unsigned char unknown010[0x10];
            ASMovieRootBase* pASRoot;
        };

        // src: PDB 1.10.155 (class, base, GetASMovieRoot)
        class DisplayObject : public DisplayObjectBase
        {
        public:
            ASMovieRootBase* GetASMovieRoot() const { return pASRoot; }
        };

        // src: PDB 1.10.155 (class, the focus-moved enumeration)
        enum FocusMovedType
        {
            GFx_FocusMovedByMouse = 1,
            GFx_FocusMovedByKeyboard = 2,
            GFx_FocusMovedByAS = 3
        };

        // src: PDB 1.10.155 (class, base, the focus-event enumeration, GetMovieImpl)
        class InteractiveObject : public DisplayObject
        {
        public:
            enum FocusEventType
            {
                KillFocus = 0,
                SetFocus = 1
            };

            MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
        };

        // src: PDB 1.10.155 (class, base, members pDocument and Flags, the link-event enumeration, GetBeginIndex,
        // GetEndIndex, IsHtml, MayHaveUrl, IsUrlUnderMouseCursor, GetCharIndexAtPoint, GetTextAndParagraphFormat); the
        // HTML flag is 0x2 (a literal, the PDB lacks the enumerator); the members around them are gaps
        class TextField : public InteractiveObject
        {
        public:
            enum LinkEvent
            {
                Link_press = 0,
                Link_release = 1,
                Link_rollover = 2,
                Link_rollout = 3
            };

            unsigned __int64 GetBeginIndex() const;
            unsigned __int64 GetEndIndex() const;
            bool IsHtml() const { return (Flags & 0x2) != 0; }
            bool MayHaveUrl() const { return pDocument->MayHaveUrl(); }
            bool IsUrlUnderMouseCursor(unsigned int mouse, Render::PointF* point = 0, Range* span = 0);
            unsigned __int64 GetCharIndexAtPoint(float atX, float atY) { return pDocument->GetCharIndexAtPoint(atX, atY); }
            bool GetTextAndParagraphFormat(const Render::Text::TextFormat** format, const Render::Text::ParagraphFormat** paragraph, unsigned __int64 index)
            {
                return pDocument->GetTextAndParagraphFormat(format, paragraph, index);
            }

        private:
            unsigned char unknown028[0xb8];
            Ptr<Render::Text::DocView> pDocument;
            unsigned char unknown0e8[0x14];
            unsigned long Flags;
            unsigned char unknown100[0x48];
        };

        namespace Text
        {
            class StyleManager;
        }

        class AvmSpriteBase;
        class AvmButtonBase;
        class AvmTextFieldBase;
        class AvmDisplayObjContainerBase;
        class AvmInteractiveObjBase;

        // src: PDB 1.10.155 (class, the first twelve slots)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
            virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
            virtual AvmSpriteBase* ToAvmSpriteBase() = 0;
            virtual AvmButtonBase* ToAvmButttonBase() = 0;
            virtual AvmTextFieldBase* ToAvmTextFieldBase() = 0;
            virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
            virtual const char* GetAbsolutePath(String*) const = 0;
            virtual bool HasEventHandler(const EventId&) const = 0;
            virtual bool OnEvent(const EventId&) = 0;
            virtual void OnEventLoad() = 0;
            virtual void OnEventUnload() = 0;
            virtual bool OnUnloading(bool) = 0;
        };

        // src: PDB 1.10.155 (class, base, the next ten slots)
        class AvmInteractiveObjBase : public AvmDisplayObjBase
        {
        public:
            virtual bool ActsAsButton() const = 0;
            virtual unsigned int GetCursorType() const = 0;
            virtual void CloneInternalData(const InteractiveObject*) = 0;
            virtual void CopyPhysicalProperties(const InteractiveObject*) = 0;
            virtual void OnFocus(InteractiveObject::FocusEventType, InteractiveObject*, unsigned int, FocusMovedType) = 0;
            virtual void OnGettingKeyboardFocus(unsigned int, FocusMovedType) = 0;
            virtual bool OnKeyEvent(const EventId&, int*) = 0;
            virtual bool OnLosingKeyboardFocus(InteractiveObject*, unsigned int, FocusMovedType) = 0;
            virtual bool IsFocusEnabled(FocusMovedType) const = 0;
            virtual bool IsTabable() const = 0;
        };

        // src: PDB 1.10.155 (class, base, the next eleven slots)
        class AvmTextFieldBase : public AvmInteractiveObjBase
        {
        public:
            virtual const Text::StyleManager* GetStyleSheet() const = 0;
            virtual bool HasStyleSheet() const = 0;
            virtual void NotifyChanged() = 0;
            virtual void OnLinkEventEx(TextField::LinkEvent, unsigned int, unsigned int);
            virtual bool OnMouseEvent(const EventId&) = 0;
            virtual bool OnCharEvent(wchar_t, unsigned int) = 0;
            virtual void OnScroll() = 0;
            virtual bool OnEditorInsertingText(unsigned __int64, unsigned __int64, const wchar_t*, unsigned int) = 0;
            virtual bool OnEditorRemovingText(unsigned __int64, unsigned __int64, unsigned int) = 0;
            virtual bool UpdateTextFromVariable() = 0;
            virtual void UpdateVariable() = 0;
        };

        // src: PDB 1.10.155 (class, vfptr)
        class AvmDisplayObjContainerBase
        {
        public:
            virtual ~AvmDisplayObjContainerBase();
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class ASRefCountCollector;
            class STPtr;
            class Value;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first slots, AddRef, Release, ReleaseInternal,
            // the States enumerators); the reference count is the low 22 bits, the state bits are 28 to 30 and the
            // to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators); the collector links before it
            // are one gap; the access and friend lines are the library's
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

            private:
                enum States
                {
                    State_InUse,
                    State_InCycle,
                    State_Garbage,
                    State_Root,
                    State_Removed,
                    State_TempInUse
                };

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;

                void Increment() const { ++RefCount; }
                unsigned Decrement() const { return --RefCount & 0x3fffffu; }

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void SetState(States newState) const { RefCount = (RefCount & ~(7u << 28)) | ((newState & 7u) << 28); }
                void ReleaseInternal() const;

            protected:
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
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy); defined after its class, as the library's header does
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

            // src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer, the conversion to a
            // pointer, GetPtr, the constructor and destructor); a pointer with its low bit set holds no reference
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& operator=(Pointee* newObject)
                {
                    return SetPtr(newObject);
                }

                Pointee* operator->() const { return pObject; }
                operator Pointee*() const { return pObject; }
                Pointee* GetPtr() const { return pObject; }

                SPtr& SetPtr(Pointee* newPtr)
                {
                    if (newPtr != pObject)
                    {
                        if (newPtr)
                            newPtr->AddRef();
                        Release();
                        pObject = newPtr;
                    }
                    return *this;
                }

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

            class Value;

            // src: PDB 1.10.155 (class, base, Construct, the other slots of the property access left unnamed by offset; the
            // members after the reference count are one gap)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknown030();
                virtual void unknown038();
                virtual void unknown040();
                virtual void unknown048();
                virtual void unknown050();
                virtual void unknown058();
                virtual void Construct(Value&, unsigned int, const Value*, bool) = 0;
                virtual void unknown068();
                virtual void unknown070();
                virtual void unknown078();
                virtual void unknown080();
                virtual void unknown088();
                virtual void unknown090();
                virtual void unknown098();

                unsigned char unknown028_[0x18];
            };

            // src: PDB 1.10.155 (class, base)
            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (class, base, members Type, CurrentTarget, Target and Phase)
                    class Event : public fl::Object
                    {
                    public:
                        ASString Type;
                        SPtr<fl::Object> CurrentTarget;
                        SPtr<fl::Object> Target;
                        unsigned int Phase;
                    };

                    // src: PDB 1.10.155 (class, base, member Text, SetText)
                    class TextEvent : public Event
                    {
                    public:
                        void SetText(const ASString& text) { Text = text; }

                        ASString Text;
                    };

                    // src: PDB 1.10.155 (class, members, WillTrigger, Dispatch)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        bool WillTrigger(const ASString& eventType, bool capturing) const;
                        bool Dispatch(Event* sent, GFx::DisplayObject* owner);

                        unsigned char unknown040[0x18];
                    };
                }

                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (class, base, members controllerIdx and buttonIdx, SetControllerIdx, SetButtonIdx)
                    class TextEventEx : public fl_events::TextEvent
                    {
                    public:
                        void SetControllerIdx(unsigned int index) { controllerIdx = index; }
                        void SetButtonIdx(unsigned int index) { buttonIdx = index; }

                        unsigned long controllerIdx;
                        unsigned long buttonIdx;
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (classes, bases)
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        unsigned char unknown058[0x18];
                    };
                }
            }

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

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, GetKind, the release helpers)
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

                Value() : Flags(0) {}
                Value(bool flag) : Flags(kBoolean), value(flag) {}
                Value(const ASString& v);

                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType valueKind) { return valueKind == kString; }
                bool IsString() const { return IsString(GetKind()); }
                static bool IsObject(const KindType valueKind) { return valueKind > kNamespace && valueKind < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }
                static bool IsUndefined(const KindType valueKind) { return valueKind == kUndefined; }
                bool IsUndefined() const { return IsUndefined(GetKind()); }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS._1.VObj == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObjectA() const { return value.VS._1.VObj; }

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
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(bool flag) { VBool = flag; }
                    VU(ASStringNode* node) { VS._1.VStr = node; }

                    operator ASStringNode*() const { return VS._1.VStr; }

                    bool VBool;
                    double VNumber;
                    VStruct VS;
                };

            public:
                // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
                static bool IsRefCounted(const KindType valueKind) { return valueKind > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void SetKind(KindType newKind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(newKind); }
                void SetWeakRef(bool isWeak) { Flags = (Flags & ~0x200) | (-static_cast<long>(isWeak) & 0x200); }

                void AddRefString() const { value.VS._1.VStr->AddRef(); }

                void ReleaseWeakRef();

                void ReleaseInternal();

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

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak proxy the value holds let go; the value becomes undefined
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // src: PDB 1.10.155 (class, members HandleException and ExceptionObj, IsException, IgnoreException; the members
            // between are gaps)
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                void IgnoreException() { HandleException = false; }

                unsigned char unknown000[0xa8];
                bool HandleException;
                unsigned char unknown0a9[0x227];
            };

            // src: PDB 1.10.155 (class, base, members TextEventClass, TextEventExClass and ExtensionsEnabled,
            // ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                template <class Made>
                bool ConstructInstance(SPtr<Made>& result, Object* maker, unsigned int count, const Value* args)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), maker, count, args);
                }

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);

            public:
                unsigned char unknown2d0[0x78];
                SPtr<Class> TextEventClass;
                SPtr<Class> TextEventExClass;
                unsigned char unknown358[0x68];
                bool ExtensionsEnabled;
                unsigned char unknown3c1[7];
            };

            // src: PC_PDB_2019 0x1420dbef0 (function name, parameter names, the local v)
            // @f4-second-body 0x1420dbef0
            bool ASVM::_constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv)
            {
                Value v;
                classObj->Construct(v, argc, argv, true);

                if (!IsException() && !v.IsNullOrUndefined())
                {
                    pobj = v.GetObjectA();
                    return true;
                }

                pobj = 0;

                if (IsException())
                    IgnoreException();

                return false;
            }

            // src: PDB 1.10.155 (enumeration)
            enum BuiltinType
            {
                AS3Builtin_textInput = 62
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (class, base, members pAVM and BuiltinsMgr, GetStringManager, GetAVM; the members between
            // are gaps)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                __forceinline StringManager* GetStringManager() { return &BuiltinsMgr; }
                ASVM* GetAVM() const { return pAVM.GetPtr(); }

            private:
                unsigned char unknown028[0x20];
                AutoPtr<ASVM> pAVM;
                unsigned char unknown058[0x108];
                StringManager BuiltinsMgr;
            };

            // src: PDB 1.10.155 (class, bases, members pAS3CollectiblePtr, pAS3RawPtr, pDispObj, pClassName, AppDomain and
            // Flags, GetDispObj, GetAS3Root, GetAS3Obj)
            class AvmDisplayObj : public AvmDisplayObjBase, public NewOverrideBase<323>
            {
            public:
                GFx::DisplayObject* GetDispObj() const { return pDispObj; }
                MovieRoot* GetAS3Root() const;

                // the script object of the display object; a pointer with its low bit set is read without it
                Instances::fl_display::DisplayObject* GetAS3Obj() const;

                SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
                Instances::fl_display::DisplayObject* pAS3RawPtr;
                GFx::DisplayObject* pDispObj;
                const char* pClassName;
                void* AppDomain;
                unsigned char Flags;
            };

            // src: PC_PDB_2019 0x1420a0940 (function name)
            // @f4-second-body 0x1420a0940
            MovieRoot* AvmDisplayObj::GetAS3Root() const
            {
                return static_cast<MovieRoot*>(pDispObj->GetASMovieRoot());
            }

            // src: PDB 1.10.155 (GetAS3Obj); the library declares it force-inlined and defines it after the class,
            // written as the plain keyword
            __forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
            {
                union
                {
                    unsigned __int64 bits;
                    Instances::fl_display::DisplayObject* ptr;
                } holder;

                holder.ptr = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.pObject;

                if (holder.bits & 1)
                    holder.bits -= 1;

                return holder.ptr;
            }

            // src: PDB 1.10.155 (class, base, GetIntObj, GetMovieImpl)
            class AvmInteractiveObj : public AvmDisplayObj
            {
            public:
                InteractiveObject* GetIntObj() const { return static_cast<InteractiveObject*>(pDispObj); }
                MovieImpl* GetMovieImpl() const { return GetIntObj()->GetMovieImpl(); }

                unsigned char unknown038[0x10];
            };

            // The library's AvmInteractiveObj::OnEvent is out of line and has no name in the shared map.
            // src: PC_PDB_2019 Scaleform_GFx_AS3_AvmInteractiveObj_OnEvent (no map name; PDB 1.10.155: AvmInteractiveObj::OnEvent(const EventId&))
            bool Scaleform_GFx_AS3_AvmInteractiveObj_OnEvent(AvmInteractiveObj* self, const EventId& eventId);

            // src: PDB 1.10.155 (class, bases, GetTextField)
            class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
            {
            public:
                __forceinline TextField* GetTextField() const { return static_cast<TextField*>(pDispObj); }

                virtual bool OnMouseEvent(const EventId& event);
            };

            // src: PC_PDB_2019 0x1420bc440 (function name, parameter name, the locals p, ptextFmt, evt and params)
            // written after the Scaleform GFx 4.3 source
            bool AvmTextField::OnMouseEvent(const EventId& event)
            {
                Scaleform_GFx_AS3_AvmInteractiveObj_OnEvent(this, event);

                if (event.Id == EventId::Event_Click)
                {
                    TextField* textField = GetTextField();

                    // a selection in progress fires nothing
                    if (textField->GetBeginIndex() != textField->GetEndIndex())
                        return false;

                    if (textField->IsHtml() && textField->MayHaveUrl())
                    {
                        Render::PointF p;
                        if (textField->IsUrlUnderMouseCursor(event.MouseIndex, &p))
                        {
                            unsigned __int64 charIndex = textField->GetCharIndexAtPoint(p.x, p.y);
                            if (!Alg::IsMax(charIndex))
                            {
                                const Render::Text::TextFormat* ptextFmt;
                                if (textField->GetTextAndParagraphFormat(&ptextFmt, 0, charIndex))
                                {
                                    if (ptextFmt->IsUrlSet())
                                    {
                                        const char* address = ptextFmt->GetUrl();

                                        // an "event:" link dispatches a link event with the rest of the address; any
                                        // other link goes to the movie's URL navigator
                                        MovieImpl* movie = GetMovieImpl();
                                        if (movie && String::CompareNoCase(address, "event:", sizeof("event:") - 1) == 0)
                                        {
                                            address += sizeof("event:") - 1;

                                            const ASString& linkName = GetAS3Root()->GetStringManager()->CreateString("link");
                                            Instances::fl_display::DisplayObject* scriptObj = GetAS3Obj();
                                            if (scriptObj != 0)
                                            {
                                                if (scriptObj->WillTrigger(linkName, false) || scriptObj->WillTrigger(linkName, true))
                                                {
                                                    SPtr<Instances::fl_events::TextEvent> evt;
                                                    Value params[] = { Value(linkName), Value(true), Value(true) };
                                                    ASVM* avm = GetAS3Root()->GetAVM();
                                                    avm->ConstructInstance(evt, avm->ExtensionsEnabled ? avm->TextEventExClass : avm->TextEventClass, 3, params);
                                                    evt->Target = scriptObj;
                                                    evt->SetText(GetAS3Root()->GetStringManager()->CreateString(address));

                                                    if (avm->ExtensionsEnabled)
                                                    {
                                                        Instances::fl_gfx::TextEventEx* extended = static_cast<Instances::fl_gfx::TextEventEx*>(evt.GetPtr());
                                                        extended->SetControllerIdx(event.ControllerIndex);
                                                        extended->SetButtonIdx(event.ButtonId);
                                                    }

                                                    scriptObj->Dispatch(evt, GetDispObj());
                                                }
                                            }
                                        }
                                        else
                                        {
                                            UrlNavigator* navigator = movie->GetUrlNavigator();
                                            if (!navigator)
                                                return true;

                                            navigator->NavigateToUrl(ptextFmt->GetUrl());
                                        }
                                    }
                                }
                            }
                        }
                    }

                    return true;
                }
                return false;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_OnMouseEvent

// @f4 0x1420bf030  Scaleform/gfx/as3/as3_avmtextfield.cpp:306
namespace ns_Scaleform_GFx_AS3_AvmTextField_ProceedImageSubstitution {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_AvmTextField.cpp, AvmTextField::ProceedImageSubstitution (line 305)
// src: Scaleform GFx 4.3.28, AS3_Value.h/.cpp (Value, CheckResult), AS3_Object.h/.cpp (Multiname),
//      Abc/AS3_Abc_Type.h (SPtr), AS3_GC.h (RefCountBaseGC), GFx_ASString.h, Kernel/SF_RefCount.h,
//      Render/Text/Text_Core.h (ImageDesc), Text_DocView.h (ImageSubstitutor), GFx_ImageCreator.h
// src: PC_PDB_2019 0x1420bf030

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned long UInt32;
typedef long SInt32;
typedef unsigned char UByte;
typedef unsigned char UInt8;

struct AllocInfo;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void vf11();
    virtual void Free(void* p);
    virtual void vf13();
    virtual void vf14();
    virtual MemoryHeap* GetAllocHeap(const void* p);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

struct MemAddressStub;
typedef MemAddressStub* MemAddressPtr;

class Memory
{
public:
    static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    static void* Alloc(UPInt size) { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static MemoryHeap* GetHeapByAddress(const void* p) { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(p); }
};

inline UPInt SFstrlen(const char* str)
{
    return strlen(str);
}

namespace SIMD { namespace SSE {

class InstructionSet
{
public:
    static void Prefetch(const void * p, int offset)
    {
        return _mm_prefetch( (const char*)p + offset, _MM_HINT_T1 );
    }

    template<class T>
    static void PrefetchObj( const T * obj )
    {
        static const int cacheLineSize = 32;
        switch((sizeof(T)-1)/cacheLineSize)
        {
            default:
            case 7: Prefetch(obj, 7*cacheLineSize);
            case 6: Prefetch(obj, 6*cacheLineSize);
            case 5: Prefetch(obj, 5*cacheLineSize);
            case 4: Prefetch(obj, 4*cacheLineSize);
            case 3: Prefetch(obj, 3*cacheLineSize);
            case 2: Prefetch(obj, 2*cacheLineSize);
            case 1: Prefetch(obj, 1*cacheLineSize);
            case 0: Prefetch(obj, 0*cacheLineSize);
        }
    }
};

} // SSE

typedef SSE::InstructionSet IS;

} // SIMD

template<int Stat>
class NewOverrideBase
{
public:
    void* operator new(UPInt sz) { void* p = Memory::Alloc(sz); return p; }
    void operator delete(void* p) { Memory::Free(p); }
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
    int RefCount;
};

class RefCountNTSImplCore
{
protected:
    mutable int RefCount;

public:
    RefCountNTSImplCore() : RefCount(1) { }
    virtual ~RefCountNTSImplCore();
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const { RefCount++; }
    void Release() const;
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() { }

    void* operator new(UPInt sz, MemAddressPtr adr);
    void operator delete(void* p);
    void operator delete(void* p, MemAddressPtr);
};

template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
public:
    enum { StatType = Stat };
    RefCountBaseNTS() : RefCountBaseStatImpl<RefCountNTSImpl, Stat>() { }
};

template<class C>
class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C& robj) : pObject(&robj) {}
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() { if (pObject) pObject->Release(); }
    const Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    const Ptr<C>& operator=(C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator=(C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

    UPInt Capacity;
};

template<class T, int SID> struct AllocatorLH {};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}

    T*          Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    ArrayData()
        : BaseType() { }
};

template<class ArrayData>
class ArrayBase
{
public:
    ArrayBase()
        : Data() {}

protected:
    ArrayData   Data;
};

template<class T, int SID=2, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
public:
    typedef ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >       BaseType;

    ArrayLH() : BaseType() {}
};

class LogMessageId
{
    int Id;
public:
    LogMessageId(int id = 0) : Id(id) {}
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}
};
void LogDebugMessage(LogMessageId id, const char* fmt, ...);
enum { Log_Warning = 0x21000 };

class StringBuffer
{
    char* pData;
    UPInt Size;
    UPInt BufferSize;
    UPInt GrowSize;
    mutable bool LengthIsSize;
    MemoryHeap* pHeap;

public:
    StringBuffer(MemoryHeap* pheap = Memory::GetGlobalHeap());
    ~StringBuffer();
    const char* ToCStr() const { return (pData) ? pData : ""; }
};

namespace UTF8Util {
    UPInt DecodeString(wchar_t* pbuff, const char* putf8str, SPInt bytesLen = -1);
}

namespace Render {

template <typename T> T TwipsToPixels(T x) { return T((x) / T(20.)); }
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
template <> inline double TwipsToPixels(double x) { return x * 0.05;  }

struct ImageRect
{
    int x1, y1, x2, y2;
    unsigned Width() const { return x2 - x1; }
    unsigned Height() const { return y2 - y1; }
};

template<typename T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];

    inline Matrix2x4();
    void SetIdentity();
    Matrix2x4& AppendScaling(T sx, T sy);
    inline Matrix2x4& AppendTranslation(T sx, T sy);
};

template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}

template<typename T>
inline Matrix2x4<T>& Matrix2x4<T>::AppendTranslation(T dx, T dy)
{
    M[0][3] += dx;
    M[1][3] += dy;
    return *this;
}

template<typename T>
void Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}

typedef Matrix2x4<float> Matrix2F;

class ImageBase
{
public:
    enum ImageType { Type_ImageBase, Type_Image };
    virtual ~ImageBase();
    virtual void AddRef();
    virtual void Release();
    virtual ImageType GetImageType() const;
    virtual void Reserved4();
    virtual void Reserved5();
    virtual ImageRect GetRect() const;
};

class Image : public ImageBase {};
class ImageSource : public Image {};

namespace Text {

struct ImageDesc : public RefCountBaseNTS<ImageDesc, 74>
{
    typedef Matrix2F MatrixType;

    Ptr<Image> pImage;
    float BaseLineX, BaseLineY;
    float ScreenWidth, ScreenHeight;
    MatrixType Matrix;

    ImageDesc() : BaseLineX(0), BaseLineY(0), ScreenWidth(0), ScreenHeight(0) {}
};

class DocView
{
public:
    struct ImageSubstitutor : public NewOverrideBase<74>
    {
        struct Element
        {
            wchar_t SubString[20];
            Ptr<ImageDesc> pImageDesc;
            UByte SubStringLen;
        };
        ArrayLH<Element> Elements;

        void AddImageDesc(const Element& elem);
    };

    ImageSubstitutor* CreateImageSubstitutor()
    {
        if (!pImageSubstitutor)
            pImageSubstitutor = new ImageSubstitutor;
        return pImageSubstitutor;
    }
    void SetCompleteReformatReq() { RTFlags |= RTFlags_CompleteReformatReq; }

    enum
    {
        RTFlags_ReformatReq = 0x1,
        RTFlags_CompleteReformatReq = 0x2
    };

    char pad0[0x30];
    ImageSubstitutor* pImageSubstitutor;
    char pad1[0x14b - 0x38];
    UInt8 RTFlags;
};

} // namespace Text
} // namespace Render

namespace GFx {

class ASStringManager;

struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;

    ASStringManager* GetManager() const { return pManager; }

    void    AddRef()
    {
        RefCount++;
    }
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
    bool    IsNull() const;
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other): pNode(other.pNode) {}

    ASStringNode*  pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode)
    {
    }
    ASConstString(const ASConstString& other)
    : ASStringNodeHolder(other)
    {
    }

public:
    const char* ToCStr() const          { return pNode->pData; }
    unsigned    GetSize() const         { return pNode->Size; }
    bool        IsEmpty() const         { return pNode->Size == 0; }
    bool        IsNull() const;
    ASStringNode*       GetNode() const    { return pNode; }
    ASStringManager*    GetManager() const { return pNode->GetManager(); }
    unsigned        GetLength() const;
    ASStringNode*   SubstringNode(int start, int end) const;
    char operator [] (unsigned index) const
    {
        return pNode->pData[index];
    }
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode *pnode)
    : ASConstString(pnode)
    {
        pNode->AddRef();
    }

    ASString(const ASString& src)
    : ASConstString(src)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
    ASString    Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
};

class ASStringManager
{
public:
    char pad[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;

    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

    ASString   CreateConstString(const char *pstr)
    {
        return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0));
    }
    ASStringNode*  CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
};

inline
bool ASStringNode::IsNull() const
{
    return this == pManager->GetNullStringNode();
}

inline
bool ASConstString::IsNull() const
{
    return pNode == GetManager()->GetNullStringNode();
}

class ASStringBuiltinManager
{
    ASStringNodeHolder  Builtins[65];
    ASStringManager*    pStringManager;
public:
    ASString        CreateConstString(const char *pstr) const       { return pStringManager->CreateConstString(pstr); }
    ASString        CreateEmptyString() const                       { return ASString(pStringManager->GetEmptyStringNode()); }
};

class Resource
{
public:
    virtual ~Resource();
    virtual void Reserved1();
    virtual unsigned GetResourceType() const;
    void AddRef();
    void Release();
    int RefCount;
    void* pLib;
};

class ImageResource : public Resource
{
public:
    Render::ImageBase* pImage;
    Render::ImageBase* GetImage() const { return pImage; }
};

class Log;
class FileOpener;
class ImageFileHandlerRegistry;
class Movie;

class ImageCreateInfo
{
public:
    enum CreateType
    {
        Create_Protocol,
        Create_FileImage,
        Create_ExportImage,
        Create_SourceImage
    };
    CreateType      Type;
    MemoryHeap*     pHeap;
    unsigned        Use;
    unsigned        RUse;
    Log*            pLog;
    FileOpener*     pFileOpener;
    ImageFileHandlerRegistry* pIFHRegistry;
    Movie*          pMovie;

    ImageCreateInfo(CreateType type, MemoryHeap* heap = 0, unsigned imageUse = 1,
                    unsigned resourceUse = 1)
    : Type(type), pHeap(heap), Use(imageUse), RUse(resourceUse),
      pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0)
    {
    }
};

class String;

class ImageCreator : public RefCountVImpl
{
public:
    virtual Render::Image* LoadProtocolImage(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* LoadImageFile(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* LoadExportedImage(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* CreateImage(const ImageCreateInfo& info, Render::ImageSource* source);
};

class StateBag
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(int state, RefCountVImpl* pstate);
    virtual RefCountVImpl* GetStateAddRef(int state) const;

    inline Ptr<ImageCreator> GetImageCreator() const;
};

inline Ptr<ImageCreator> StateBag::GetImageCreator() const
{
    return *(ImageCreator*)GetStateAddRef(14);
}

class MovieDef : public Resource, public StateBag
{
};

class MovieDefImpl : public MovieDef
{
};

template<class Derived>
class LogBase
{
public:
    virtual ~LogBase();
    void LogScriptWarning(const char* pfmt, ...) const;
};

class DisplayObjectBaseRoot
{
public:
    virtual ~DisplayObjectBaseRoot();
    virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5();
    virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25();
    virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf30();
    virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39(); virtual void vf40();
    virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44(); virtual void vf45();
    virtual void vf46(); virtual void vf47(); virtual void vf48(); virtual void vf49(); virtual void vf50();
    virtual void vf51(); virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual void vf55();
    virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59(); virtual void vf60();
    virtual void vf61(); virtual void vf62(); virtual void vf63(); virtual void vf64(); virtual void vf65();
    virtual MovieDefImpl* GetResourceMovieDef() const;
    int RefCount;
    void* pWeakProxy;
};

class DisplayObjectBase : public DisplayObjectBaseRoot, public LogBase<DisplayObjectBase>
{
};

class DisplayObject : public DisplayObjectBase
{
public:
    ASString GetName() const;
};

class TextField : public DisplayObject
{
public:
    Render::Text::DocView::ImageSubstitutor* CreateImageSubstitutor() { return pDocument->CreateImageSubstitutor(); }
    void ForceCompleteReformat() { pDocument->SetCompleteReformatReq(); }
    void AddIdImageDescAssoc(const char* idStr, Render::Text::ImageDesc* pdesc);
    void SetDirtyFlag();

    char pad[0xe0 - 0x20];
    Render::Text::DocView* pDocument;
};

namespace AS3 {

typedef ASStringBuiltinManager StringManager;

class WeakProxy
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            Memory::Free(this);
    }
    int RefCount;
};

class Object;
class Class;
class ThunkInfo;
class Traits;
class VM;
class VMAppDomain;
class Multiname;
namespace Instances { class Function; class ThunkFunction; namespace fl { class Namespace; } }
namespace InstanceTraits { class Traits; }
namespace ClassTraits { class Traits; }

class CheckResult
{
public:
    CheckResult(bool r)
        : Result(r)
    {
    }
    CheckResult(const CheckResult& other)
        : Result(other.Result)
    {
    }
    ~CheckResult()
    {
    }

public:
    operator bool() const
    {
        return Result;
    }
    void DoNotCheck() const
    {
    }

    CheckResult& operator =(bool v)
    {
        Result = v;
        return *this;
    }

private:
    CheckResult& operator =(const CheckResult& other);

private:
    bool Result;
};

template <int Stat>
class RefCountBaseGC
{
    enum
    {
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0
    };

    void Increment() const
    {
        ++RefCount;
    }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }

public:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
    inline void Release() const;

private:
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();

    void*    pRCC;
    void*    pNext;
    void*    pPrev;

    mutable UInt32 RefCount;
};

template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;

    Decrement();
    ReleaseInternal();
}

class GASRefCountBase : public RefCountBaseGC<328>
{
};

template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;

public:
    SPtr(ObjType* v = 0)
        : pObject(v)
    {
        AddRef();
    }
    SPtr(const SPtr<ObjType>& other)
        : pObject(other.pObject)
    {
        AddRef();
    }
    ~SPtr();

public:
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
    SelfType& SetPtr(ObjType* p);

    ObjType* operator->() const
    {
        return pObject;
    }
    ObjType& operator*() const
    {
        return *pObject;
    }
    ObjType*  GetPtr() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }

private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }

private:
    mutable ObjType* pObject;
};

enum BuiltinTraitsType
{
    Traits_QName = 12
};

class Traits
{
public:
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsInstanceTraits() const { return (~IsClass & 1) != 0; }

    char pad0[0x70];
    UInt8 b0 : 1;
    UInt8 b1 : 1;
    UInt8 b2 : 1;
    UInt8 b3 : 1;
    UInt8 b4 : 1;
    UInt8 IsClass : 1;
    char pad1[4];
    BuiltinTraitsType TraitsType;
};

class Object : public GASRefCountBase
{
public:
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual CheckResult GetProperty(const Multiname& prop_name, class Value& value);

    Traits& GetTraits() const { return *pTraits; }

    Traits* pTraits;
};

namespace Instances { namespace fl {

class Namespace : public GASRefCountBase
{
};

class QName : public Object
{
public:
    const ASString& GetLocalName() const { return LocalName; }

    char pad[0x10];
    ASString LocalName;
    SPtr<Namespace> Ns;
};

} // namespace fl

namespace fl_display {

class BitmapData : public Object
{
public:
    ImageResource* GetImageResource();
};

} // namespace fl_display
} // namespace Instances

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure
    };

    typedef double Number;

    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }

    Value() : Flags(kUndefined)
    {
    }

    inline Value(const ASString& v);

    ~Value()
    {
        Release();
    }

    inline void AssignUnsafe(const Value& other);
    inline void Assign(const ASString& v);
    Value& operator =(const ASString& v) { Assign(v); return *this; }

    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }

    static bool IsString(const KindType k) { return k == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }

    ASString AsString() const
    {
        return ASString(value);
    }
    Object* GetObject() const
    {
        return value.VS._1.VObj;
    }
    ASStringNode* GetStringNode() const
    {
        return value;
    }

    CheckResult Convert2NumberInline(Number& result) const;
    CheckResult Convert2Number(Number& result) const
    {
        return Convert2NumberInline(result);
    }
    CheckResult Convert2String(ASString& result) const;
    CheckResult Convert2String(StringBuffer& result) const;
    inline CheckResult ToStringValue(StringManager& sm);

private:
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

    void SetWeakRef(bool v = true)
    {
        Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
    }
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }

    void AddRefString() const
    {
        value.VS._1.VStr->AddRef();
    }
    inline void AddRefObject() const;
    inline void AddRefClosure() const;
    inline void AddRefInternal() const;
    inline void ReleaseInternal();

    inline void AddRefWeakRef() const;
    inline void ReleaseWeakRef();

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

private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}

        WeakProxy* pWeakProxy;
    };

    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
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
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }

    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return VNumber; }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }

    public:
        double  VNumber;
        VStruct VS;
    };

private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};

inline
void Value::AddRefObject() const
{
    if (value.VS._1.VObj)
        value.VS._1.VObj->AddRef();
}

inline
void Value::AddRefClosure() const
{
    if (value.VS._2.VObj)
        value.VS._2.VObj->AddRef();
}

inline void Value::AddRefInternal() const
{
    KindType k = GetKind();
    switch(k)
    {
    case kString:
        AddRefString();
        break;
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject:
    case kNamespace:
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

inline void Value::ReleaseInternal()
{
    const Value::KindType kind = GetKind();
    switch(kind)
    {
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        {
            Instances::fl::Namespace* ns = value.VS._1.VNs;

            if ((UPInt)ns & 1)
                value.VS._1.VNs = (Instances::fl::Namespace*)((UPInt)ns - 1);
            else if (ns)
                ns->Release();
        }

        break;
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject:
        {
            Object* obj = value.VS._1.VObj;

            if ((UPInt)obj & 1)
                value.VS._1.VObj = (Object*)((UPInt)obj - 1);
            else if (obj)
                obj->Release();
        }

        break;
    case kThunkClosure:
    case kVTableIndClosure:
        {
            Object* obj = value.VS._2.VObj;

            if ((UPInt)obj & 1)
                value.VS._2.VObj = (Object*)((UPInt)obj - 1);
            else if (obj)
                obj->Release();
        }

        break;
    default:
        break;
    }
}

inline void Value::AddRefWeakRef() const
{
    Bonus.pWeakProxy->AddRef();
}

inline void Value::ReleaseWeakRef()
{
    Bonus.pWeakProxy->Release();

    Bonus.pWeakProxy = 0;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;

    SetWeakRef(false);
    SetKind(kUndefined);
}

inline Value::Value(const ASString& v)
: Flags(kString)
, value(v.GetNode())
{
    if (v.IsNull())
    {
        value = (ASStringNode*)0;
        SetKind(kObject);
    }
    else
        AddRefString();
}

inline void Value::AssignUnsafe(const Value& other)
{
    if (&other != this)
    {
        SIMD::IS::PrefetchObj(&other);
        memcpy(this, &other, sizeof(Value));
        AddRef();
    }
}

inline void Value::Assign(const ASString& v)
{
    Release();
    if (v.IsNull())
    {
        value = (ASStringNode*)0;
        SetKind(kObject);
    }
    else
    {
        SetKind(kString);
        value = v.GetNode();
        AddRefString();
    }
}

inline CheckResult Value::ToStringValue(StringManager& sm)
{
    CheckResult rc = true;
    ASString r = sm.CreateEmptyString();

    if (Convert2String(r))
        *this = r;
    else
        rc = false;

    return rc;
}

inline bool IsQNameObject(const Value& v)
{
    bool result = false;

    if (v.IsObject() && v.GetObject())
    {
        Traits& tr = v.GetObject()->GetTraits();

        if (tr.GetTraitsType() == Traits_QName && tr.IsInstanceTraits())
            result = true;
    }

    return result;
}

namespace Abc
{
    enum MultinameKindBits { MN_NS_Qualified = 0x00, MN_NS_Runtime = 0x01, MN_NS_Multi = 0x02, MN_NS_Mask = 0x03, MN_NameLate = 0x04, MN_Attr = 0x08 };
    enum MultinameKind
    {
        MN_QName = MN_NS_Qualified
    };
}

class Multiname
{
public:
    inline Multiname(Instances::fl::Namespace& ns, const Value& name);
    ~Multiname();

    Abc::MultinameKind GetKind() const
    {
        return Kind;
    }
    void SetAttr(bool flag = true)
    {
        Kind = static_cast<Abc::MultinameKind>((Kind & ~Abc::MN_Attr) | (-static_cast<int>(flag) & Abc::MN_Attr));
    }

protected:
    inline void SetRTNameUnsafe(const Value& nameVal);

private:
    inline void SetFromQName(const Value& nameVal);
    inline void PostProcessName(const bool fromQName);

    void setKind(Abc::MultinameKind kind)
    {
        Kind = kind;
    }

private:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

inline Multiname::Multiname(Instances::fl::Namespace& ns, const Value& name)
: Kind(Abc::MN_QName)
, Obj(&ns)
{
    SetRTNameUnsafe(name);
}

inline void Multiname::PostProcessName(const bool fromQName)
{
    if (Name.IsString() && !fromQName)
    {
        const ASString name = Name.AsString();

        if (!name.IsEmpty() && name[0] == '@')
        {
            SetAttr();
            Name = name.Substring(1, name.GetSize());
        }
    }
}

inline void Multiname::SetFromQName(const Value& nameVal)
{
    Instances::fl::QName* qn = static_cast<Instances::fl::QName*>(nameVal.GetObject());

    Name = qn->GetLocalName();
    PostProcessName(true);

    Obj = qn->Ns;

    setKind((Abc::MultinameKind)(GetKind() & ~Abc::MN_NameLate & ~Abc::MN_NS_Multi));
}

inline void Multiname::SetRTNameUnsafe(const Value& nameVal)
{
    if (IsQNameObject(nameVal))
        SetFromQName(nameVal);
    else
    {
        Name.AssignUnsafe(nameVal);
        PostProcessName(false);
    }
}

class VM
{
public:
    char pad0[0x10];
    StringManager& StringManagerRef;
    char pad1[0x1a0 - 0x18];
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;

    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }
    Instances::fl::Namespace& GetPublicNamespace() const
    {
        return *PublicNamespace;
    }
    VMAppDomain& GetCurrentAppDomain() const
    {
        return *CurrentDomain;
    }
    bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);
};

class AvmTextField
{
public:
    char pad[0x18];
    DisplayObject* pDispObj;

    TextField* GetTextField() const
    {
        return static_cast<TextField*>(pDispObj);
    }
    ASString GetName() const { return pDispObj->GetName(); }
    void SetDirtyFlag() { GetTextField()->SetDirtyFlag(); }

    void ProceedImageSubstitution(VM& vm, int idx, const Value& ve);
};

void AvmTextField::ProceedImageSubstitution(VM& vm, int idx, const Value& ve)
{
    using namespace Render;

    if (ve.IsObject())
    {
        TextField* ptextField = GetTextField();
        Object* peobj = ve.GetObject();
        Value val;
        Text::DocView::ImageSubstitutor* pimgSubst = ptextField->CreateImageSubstitutor();
        if (!pimgSubst)
            return;
        Text::DocView::ImageSubstitutor::Element isElem;

        AS3::Multiname mn(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("subString"));
        if (peobj->GetProperty(mn, val))
        {
            val.ToStringValue(vm.GetStringManager()).DoNotCheck();
            ASString str = ASString(val.GetStringNode());
            UPInt wstrLen = str.GetLength();

            if (wstrLen > 15)
            {
                ptextField->LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - length of subString should not exceed 15 characters",
                    GetName().ToCStr(), idx);
                return;
            }
            UTF8Util::DecodeString(isElem.SubString, str.ToCStr(), str.GetSize() + 1);
            isElem.SubStringLen = (UByte)wstrLen;
        }
        else
        {
            ptextField->LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - subString should be specified",
                GetName().ToCStr(), idx);
            return;
        }
        float screenWidth = 0, screenHeight = 0;
        float origWidth = 0, origHeight = 0;
        float baseLineX = 0, baseLineY = 0;
        const char* idStr = 0;
        Ptr<Render::Image> img;

        AS3::Multiname mn1(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("image"));
        if (peobj->GetProperty(mn1, val))
        {
            if (vm.IsOfType(val, "flash.display.BitmapData", vm.GetCurrentAppDomain()))
            {
                Instances::fl_display::BitmapData* pbmpData = static_cast<Instances::fl_display::BitmapData*>(val.GetObject());
                ImageResource* pimgRes = pbmpData->GetImageResource();
                Ptr<MovieDefImpl> md = pDispObj->GetResourceMovieDef();
                if (pimgRes->GetImage()->GetImageType() != Render::ImageBase::Type_ImageBase)
                    img = static_cast<Render::Image*>(pimgRes->GetImage());
                else
                {
                    if (!md->GetImageCreator())
                        LogDebugMessage(Log_Warning, "ImageCreator is null in ProceedImageSubstitution");
                    else
                    {
                        ImageCreateInfo cinfo(ImageCreateInfo::Create_SourceImage, Memory::GetHeapByAddress(this));
                        img = *md->GetImageCreator()->CreateImage(cinfo, static_cast<Render::ImageSource*>(pimgRes->GetImage()));
                    }
                }
                if (img)
                {
                    Render::ImageRect dimr = img->GetRect();
                    origWidth  = (float)dimr.Width();
                    origHeight = (float)dimr.Height();
                    screenWidth  = PixelsToTwips(origWidth);
                    screenHeight = PixelsToTwips(origHeight);
                    if (origWidth == 0 || origHeight == 0)
                    {
                        ptextField->LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - image has one zero dimension",
                            GetName().ToCStr(), idx);
                        return;
                    }
                }
            }
        }
        if (!img)
        {
            ptextField->LogScriptWarning("%s.setImageSubstitutions() failed for #%d element - 'image' is not specified or not a BitmapData",
                GetName().ToCStr(), idx);
            return;
        }
        AS3::Multiname mn2(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("width"));
        if (peobj->GetProperty(mn2, val))
        {
            Value::Number v;
            val.Convert2Number(v).DoNotCheck();
            screenWidth = (float)PixelsToTwips(v);
        }
        AS3::Multiname mn3(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("height"));
        if (peobj->GetProperty(mn3, val))
        {
            Value::Number v;
            val.Convert2Number(v).DoNotCheck();
            screenHeight = (float)PixelsToTwips(v);
        }
        AS3::Multiname mn4(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("baseLineX"));
        if (peobj->GetProperty(mn4, val))
        {
            Value::Number v;
            val.Convert2Number(v).DoNotCheck();
            baseLineX = (float)PixelsToTwips(v);
        }
        AS3::Multiname mn5(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("baseLineY"));
        if (peobj->GetProperty(mn5, val))
        {
            Value::Number v;
            val.Convert2Number(v).DoNotCheck();
            baseLineY = (float)PixelsToTwips(v);
        }
        else
        {
            baseLineY = origHeight - PixelsToTwips(1.0f);
        }
        AS3::Multiname mn6(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("id"));
        StringBuffer sb;
        if (peobj->GetProperty(mn6, val))
        {
            val.Convert2String(sb).DoNotCheck();
            idStr = sb.ToCStr();
        }

        isElem.pImageDesc = *new((MemAddressPtr)ptextField) Text::ImageDesc;
        isElem.pImageDesc->pImage       = img;
        isElem.pImageDesc->BaseLineX    = TwipsToPixels(baseLineX);
        isElem.pImageDesc->BaseLineY    = TwipsToPixels(baseLineY);
        isElem.pImageDesc->ScreenWidth  = screenWidth;
        isElem.pImageDesc->ScreenHeight = screenHeight;
        if (idStr)
            ptextField->AddIdImageDescAssoc(idStr, isElem.pImageDesc);
        isElem.pImageDesc->Matrix.AppendTranslation(-isElem.pImageDesc->BaseLineX, -isElem.pImageDesc->BaseLineY);
        isElem.pImageDesc->Matrix.AppendScaling(isElem.pImageDesc->ScreenWidth/origWidth,
            isElem.pImageDesc->ScreenHeight/origHeight);

        pimgSubst->AddImageDesc(isElem);
        ptextField->ForceCompleteReformat();
        SetDirtyFlag();
    }
}

}}} // Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_AvmTextField_ProceedImageSubstitution

// @f4 0x1420c0320  Scaleform/gfx/as3/as3_movieroot.cpp:3570
namespace ns_Scaleform_GFx_AS3_MovieRoot_ProcessLoadQueueEntry {
// src: PC_PDB_2019 0x1420c0320 (function name, parameter names, the locals data, fileLen, binaryData, fileName, loc, rootPath, buf, url, urlStrGfx, bilinearImage, stripped, icinfo, rh, ccinfo and appDomain)
// src: PDB 1.10.155 (class, struct, enumeration, member, method names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
typedef unsigned char UByte;

struct AllocInfo;
class SysAllocPaged;

// src: PDB 1.10.155 (struct, the intrusive list node base of the heap; its two link unions are one gap)
template <class T>
struct ListNode
{
    unsigned char unknown000[0x10];
};

// src: PDB 1.10.155 (class, base and its slots up to Free)
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t, SysAllocPaged*) = 0;
    virtual void DestroyArena(size_t) = 0;
    virtual bool ArenaIsEmpty(size_t) = 0;
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
    virtual void SetLimitHandler(LimitHandler*) = 0;
    virtual void SetLimit(size_t) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(size_t, const AllocInfo* = 0) = 0;
    virtual void* Alloc(size_t, size_t, const AllocInfo* = 0) = 0;
    virtual void* Realloc(void*, size_t) = 0;
    virtual void Free(void*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (Free, AllocInHeap)
class Memory
{
public:
    static void Free(void* block) { Scaleform_Memory_pGlobalHeap->Free(block); }
    static void* AllocInHeap(MemoryHeap* from, size_t amount) { return from->Alloc(amount); }
};

// src: PDB 1.10.155 (class template, the placement of an object in a heap, the delete operators)
template <int Tag>
class NewOverrideBase
{
public:
    static void* operator new(size_t amount, MemoryHeap* from) { return Memory::AllocInHeap(from, amount); }
    static void operator delete(void* block) { Memory::Free(block); }
    static void operator delete(void* block, MemoryHeap*) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignments, the accessors); the library declares every member forced inline, written here as the plain keyword
template <class Elem>
class Ptr
{
public:
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(Elem& target) : pObject(&target) {}
    __forceinline Ptr(Elem* raw)
    {
        if (raw)
            raw->AddRef();
        pObject = raw;
    }
    __forceinline Ptr(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    __forceinline ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    __forceinline const Ptr& operator=(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = other.pObject;
        return *this;
    }
    __forceinline const Ptr& operator=(Elem* raw)
    {
        if (raw)
            raw->AddRef();
        if (pObject)
            pObject->Release();
        pObject = raw;
        return *this;
    }
    __forceinline const Ptr& operator=(Elem& target)
    {
        if (pObject)
            pObject->Release();
        pObject = &target;
        return *this;
    }
    __forceinline Elem* GetPtr() const { return pObject; }
    __forceinline Elem& operator*() const { return *pObject; }
    __forceinline Elem* operator->() const { return pObject; }
    __forceinline operator Elem*() const { return pObject; }

private:
    Elem* pObject;
};

// src: PDB 1.10.155 (class template, members pObject and Owner, the accessors)
template <class Elem>
class AutoPtr
{
public:
    Elem* GetPtr() const { return pObject; }
    Elem* operator->() const { return pObject; }
    Elem& operator*() const { return *pObject; }

private:
    Elem* pObject;
    bool Owner;
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the global-heap array allocator)
template <int StatTag>
class AllocatorBaseGH
{
public:
    static void Free(void* block)
    {
        if (block)
            Memory::Free(block);
    }
};

// src: PDB 1.10.155 (class template, the construction and destruction of plain elements)
template <class T>
class ConstructorPOD
{
public:
    static void DestructArray(T*, size_t) {}
};

// src: PDB 1.10.155 (struct template, bases)
template <class T, int StatTag>
struct AllocatorGH_POD : public AllocatorBaseGH<StatTag>, public ConstructorPOD<T>
{
};

// src: PDB 1.10.155 (class template, the construction and destruction of movable elements)
template <class T>
class ConstructorMov
{
public:
    static void DestructArray(T* items, size_t n)
    {
        for (size_t i = n; i > 0; --i)
            items[i - 1].~T();
    }
};

// src: PDB 1.10.155 (struct template, bases)
template <class T, int StatTag>
struct AllocatorGH : public AllocatorBaseGH<StatTag>, public ConstructorMov<T>
{
};

// src: PDB 1.10.155 (struct template, members Data, Size and Policy, the destructor)
template <class T, class AllocType, class PolicyType>
struct ArrayDataBase
{
    ArrayDataBase() : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        AllocType::DestructArray(Data, Size);
        AllocType::Free(Data);
    }
    T* Data;
    size_t Size;
    PolicyType Policy;
};

// src: PDB 1.10.155 (struct template, base)
template <class T, class AllocType, class PolicyType>
struct ArrayData : ArrayDataBase<T, AllocType, PolicyType>
{
};

// src: PDB 1.10.155 (class template, member Data, the constructor)
template <class DataType>
class ArrayBase
{
public:
    ArrayBase() {}
    DataType Data;
};

// src: PDB 1.10.155 (class template, base, the constructor)
template <class T, int StatTag, class Policy>
class ArrayPOD : public ArrayBase<ArrayData<T, AllocatorGH_POD<T, StatTag>, Policy> >
{
public:
    ArrayPOD() {}
};

// src: PDB 1.10.155 (class template, base, the constructor)
template <class T, int StatTag, class Policy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, StatTag>, Policy> >
{
public:
    Array() {}
};

// src: PDB 1.10.155 (class, the reference count with its virtual destructor; the non-thread-safe counter is released out of line)
class RefCountNTSImplCore
{
public:
    virtual ~RefCountNTSImplCore();

protected:
    int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef, Release)
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    __forceinline void AddRef() const { const_cast<RefCountNTSImpl*>(this)->RefCount++; }
    void Release() const;
};

// src: PDB 1.10.155 (class, the thread-safe reference count with its virtual destructor)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, base, AddRef and Release, both out of line)
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: PDB 1.10.155 (class, base, the virtual AddRef and Release)
class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void AddRef();
    virtual void Release();
};

class WeakPtrProxy;

// src: PDB 1.10.155 (class, base, member pWeakProxy)
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
public:
    virtual ~RefCountWeakSupportImpl();

protected:
    WeakPtrProxy* pWeakProxy;
};

// src: PDB 1.10.155 (class template, base, the delete operator)
template <class ParentT, int StatTag>
class RefCountBaseStatImpl : public ParentT
{
public:
    static void operator delete(void* block) { Memory::Free(block); }
};

// src: PDB 1.10.155 (class template, bases)
template <class T, int StatTag>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, bases)
template <class T, int StatTag>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, StatTag>
{
};

// src: PDB 1.10.155 (class template, bases)
template <class T, int StatTag>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, StatTag>
{
};

// src: PDB 1.10.155 (struct, the base of the raw atomic operations)
struct AtomicOpsRawBase
{
};

// src: PDB 1.10.155 (struct, base, the four-byte exchange-add)
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
    static long ExchangeAdd_NoSync(volatile long* target, long amount) { return _InterlockedExchangeAdd(target, amount); }
};

// src: PDB 1.10.155 (struct template, base)
template <class Ops4>
struct AtomicOpsRaw_DefImpl : public Ops4
{
};

// src: PDB 1.10.155 (struct template, the raw operations by size)
template <int Bytes>
struct AtomicOpsRaw;

// src: PDB 1.10.155 (struct, base)
template <>
struct AtomicOpsRaw<4> : public AtomicOpsRaw_DefImpl<AtomicOpsRaw_4ByteImpl>
{
};

// src: PDB 1.10.155 (class template, the exchange-add through the union of the value and the raw word)
template <class T>
class AtomicOps
{
    typedef AtomicOpsRaw<sizeof(T)> RawOps;
    union Overlay
    {
        T typed;
        long raw;
    };

public:
    static T ExchangeAdd_NoSync(volatile T* target, T amount)
    {
        Overlay cell;
        cell.typed = amount;
        cell.raw = RawOps::ExchangeAdd_NoSync(target, cell.raw);
        return cell.typed;
    }
};

// src: PDB 1.10.155 (class, the data pointer with the heap-type bits, the data descriptor and its release; the constructors, the assignments, Clear and GetLength are out of line)
class String
{
public:
    struct DataDesc
    {
        size_t Size;
        volatile long RefCount;
        char Data[1];
        void Release()
        {
            if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }
    };
    String();
    String(const char*);
    String(const String&);
    ~String() { GetData()->Release(); }
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3)); }
    const char* ToCStr() const { return GetData()->Data; }
    size_t GetLength() const;
    void Clear();
    void operator=(const char*);
    void operator=(const String&);

private:
    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
};

size_t SFsprintf(char*, size_t, const char*, ...);

class Log;
class AmpStats;

// the global log's accessor is out of line and has no name in the shared map
// src: PC_PDB_2019 Scaleform_Log_GetGlobalLog (no map name; PDB 1.10.155: Log::GetGlobalLog())
Log* Scaleform_Log_GetGlobalLog();

class File;
class ImageFileHandlerRegistry;

// src: PDB 1.10.155 (class template, the atomic value)
template <class T>
class AtomicValueBase
{
public:
    volatile T Value;
};

// src: PDB 1.10.155 (class template, base)
template <class T>
class AtomicInt : public AtomicValueBase<T>
{
};

namespace Render
{
class Image;

// src: PDB 1.10.155 (class, base)
class ImageBase : public RefCountBaseV<Image, 3>
{
};

// src: PDB 1.10.155 (class, base)
class Image : public ImageBase
{
};
}

// src: PDB 1.10.155 (class, the empty base of the file constants)
class FileConstants
{
};

// src: PDB 1.10.155 (class, bases)
class File : public RefCountBase<File, 2>, public FileConstants
{
};

namespace GFx
{
class Movie;
class MovieImpl;
class MovieDefImpl;
class MovieDefBindStates;
class ASMovieRootBase;
class ASSupport;
class LoaderImpl;
class FileOpener;
class DisplayObjContainer;
class InteractiveObject;
class DisplayObjectBase;
class DisplayObject;
class Sprite;
class Resource;
class ImageResource;
class CharacterDef;
class MovieDataDef;
class AvmInteractiveObjBase;
class AvmDisplayObjContainerBase;
class ResourceBinding;

// src: PDB 1.10.155 (class template, the virtual destructor, the verbose switch and the warning log)
template <class T>
class LogBase
{
public:
    virtual ~LogBase();
    virtual bool IsVerboseActionErrors() const;
    void LogScriptWarning(const char*, ...) const;
};

// src: PDB 1.10.155 (class, the empty base of the file type constants)
class FileTypeConstants
{
};

// src: PDB 1.10.155 (class, base, the first five virtual slots)
class StateBag : public FileTypeConstants
{
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
};

// src: PDB 1.10.155 (class, base, the member SType)
class State : public RefCountBase<State, 2>
{
public:
    enum StateType
    {
        State_None = 0
    };
    StateType SType;
};

// src: PDB 1.10.155 (class, bases, member pLog and its accessor)
class LogState : public State, public LogBase<LogState>
{
public:
    Log* GetLog() const { return pLog ? pLog.GetPtr() : Scaleform_Log_GetGlobalLog(); }
    Ptr<Log> pLog;
};

// src: PDB 1.10.155 (class, base, members pFileOpener and pImageCreator, one gap)
class ImageCreateInfo;
class ImageCreator;

// src: PDB 1.10.155 (class, bases, the members the loader reads)
class MovieDefBindStates : public RefCountBase<MovieDefBindStates, 2>
{
public:
    Ptr<FileOpener> pFileOpener;
    unsigned char unknown018[0x38];
};

// src: PDB 1.10.155 (class, base, the loader's constants)
class Loader : public StateBag
{
public:
    enum LoadConstants
    {
        LoadAll = 0,
        LoadWaitCompletion = 1,
        LoadWaitFrame1 = 2,
        LoadOrdered = 0x10,
        LoadOnThread = 0x40,
        LoadKeepBindData = 0x80,
        LoadImageFiles = 0x10000,
        LoadDisableSWF = 0x80000,
        LoadDisableImports = 0x100000,
        LoadQuietOpen = 0x200000,
        LoadDebugHeap = 0x10000000
    };
};

// src: PDB 1.10.155 (class, base, member pLog and the three accessors the loader uses)
class URLBuilder : public State
{
public:
    enum FileUse
    {
        File_Regular = 0,
        File_Import = 1,
        File_ImageImport = 2,
        File_LoadMovie = 3,
        File_LoadVars = 4,
        File_LoadXML = 5,
        File_LoadCSS = 6,
        File_Sound = 7
    };
    // src: PDB 1.10.155 (struct, members Use, FileName and ParentPath, the constructor)
    struct LocationInfo
    {
        LocationInfo(FileUse kind, const String& name, const String& parent) : Use(kind), FileName(name), ParentPath(parent) {}
        FileUse Use;
        String FileName;
        String ParentPath;
    };
    static bool ExtractFilePath(String*);
    static bool IsProtocol(const String&);
};

// src: PDB 1.10.155 (class, base, the creation of an image for a protocol, its first slot)
class ImageCreator : public State
{
public:
    virtual Render::Image* LoadProtocolImage(const ImageCreateInfo&, const String&);
};

// src: PDB 1.10.155 (class, the identifier of a resource)
class ResourceId
{
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask = 0xffff,
        IdType_Bit_TypeMask = 0xfff0000,
        IdType_Bit_SWF = 0,
        IdType_Bit_Static = 0x10000,
        IdType_Bit_Export = 0x20000,
        IdType_Bit_GenMask = 0x30000,
        IdType_Bit_TypeShift = 0x12,
        InvalidId = 0x40000
    };
    explicit ResourceId() : Id(InvalidId) {}
    explicit ResourceId(unsigned long value) : Id(value) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}

private:
    unsigned long Id;
};

class ResourceLibBase;

// src: PDB 1.10.155 (class, base, members RefCount and pLib, its virtual slots up to the resource report)
class Resource : public NewOverrideBase<2>
{
public:
    enum ResourceType
    {
        RT_CharacterDef_Bit = 0x80,
        RT_None = 0,
        RT_Image = 1,
        RT_Font = 2,
        RT_MovieDef = 3,
        RT_SoundSample = 4,
        RT_MovieDataDef = 0x80,
        RT_ButtonDef = 0x81,
        RT_TextDef = 0x82,
        RT_EditTextDef = 0x83,
        RT_SpriteDef = 0x84,
        RT_ShapeDef = 0x85,
        RT_VideoDef = 0x86,
        RT_TypeCode_Mask = 0xff00,
        RT_TypeCode_Shift = 8
    };
    enum ResourceUse
    {
        Use_None = 0,
        Use_Bitmap = 1,
        Use_Gradient = 2,
        Use_FontTexture = 3,
        Use_SoundSample = 4,
        Use_TypeCode_Mask = 0xff
    };
    virtual ~Resource();
    virtual void unknown008();
        virtual unsigned int GetResourceTypeCode() const;
    virtual void unknown018();
    void AddRef();
    void Release();
    ResourceType GetResourceType() const { return static_cast<ResourceType>((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift); }
    AtomicInt<long> RefCount;
    ResourceLibBase* pLib;
};

// src: PDB 1.10.155 (class, the creation information of an image; the constructor and SetStates)
class ImageCreateInfo
{
public:
    enum CreateType
    {
        Create_Protocol = 0,
        Create_FileImage = 1,
        Create_ExportImage = 2,
        Create_SourceImage = 3
    };
    ImageCreateInfo(CreateType kind, MemoryHeap* from = 0, unsigned imageUse = 1, Resource::ResourceUse resUse = Resource::Use_Bitmap)
    : Type(kind), pHeap(from), Use(imageUse), RUse(resUse), pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0)
    {
    }
    void SetStates(Log* logger, FileOpener* opener, ImageFileHandlerRegistry* handlers)
    {
        pFileOpener = opener;
        pLog = logger;
        pIFHRegistry = handlers;
    }
    CreateType Type;
    MemoryHeap* pHeap;
    unsigned int Use;
    Resource::ResourceUse RUse;
    Log* pLog;
    FileOpener* pFileOpener;
    ImageFileHandlerRegistry* pIFHRegistry;
    Movie* pMovie;
};

// src: PDB 1.10.155 (class, base, the constructor)
class ImageResource : public Resource
{
public:
    ImageResource(Render::Image*, ResourceUse);
    Render::ImageBase* pImage;
    unsigned char unknown020[0x40];
    ResourceUse UseType;
};

// src: PDB 1.10.155 (class, the handle of a resource, its constructor and destructor, GetResource)
class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer = 0,
        RH_Index = 1
    };
    ResourceHandle() : HType(RH_Pointer), pResource(0) {}
    ~ResourceHandle()
    {
        if (HType == RH_Pointer && pResource)
            pResource->Release();
    }
    Resource* GetResource(const ResourceBinding*) const;
    HandleType HType;
    union
    {
        unsigned int BindIndex;
        Resource* pResource;
    };
};

// src: PDB 1.10.155 (struct, members, the constructor)
struct CharacterCreateInfo
{
    CharacterCreateInfo(CharacterDef* def, MovieDefImpl* bindDef) : pCharDef(def), pBindDefImpl(bindDef), pResource(0) {}
    CharacterDef* pCharDef;
    MovieDefImpl* pBindDefImpl;
    Resource* pResource;
};

// src: PDB 1.10.155 (class, base, the identifier)
class CharacterDef : public Resource
{
public:
    enum CharacterDefType
    {
        Unknown = 0,
        Shape = 1,
        MovieData = 2,
        Sprite = 3,
        TextField = 4,
        StaticText = 5,
        Button = 6,
        Video = 7,
        Bitmap = 8,
        EmptySprite = 9
    };
    enum
    {
        CharId_ImageMovieDef_ImageResource = 0
    };
    ResourceId Id;
};

// src: PDB 1.10.155 (class, base)
class TimelineDef : public CharacterDef
{
};

// src: PDB 1.10.155 (class, vfptr)
class ResourceReport
{
public:
    virtual void unknown000();
};

// src: PDB 1.10.155 (struct, members FileLength and the rest as one gap)
struct MovieHeaderData
{
    unsigned long FileLength;
    unsigned char unknown004[0x7c];
};

// src: PDB 1.10.155 (struct, the information about a movie; its members are not read here, so one gap, and the flag constants)
struct MovieInfo
{
    enum SWFFlagConstants
    {
        SWF_Compressed = 1,
        SWF_Stripped = 0x10
    };
    unsigned char unknown000[0x24];
};

// src: PDB 1.10.155 (class, bases, the constants of the file attributes)
class MovieDef : public Resource, public StateBag
{
public:
    enum FileAttrFlags
    {
        FileAttr_UseNetwork = 1,
        FileAttr_UseActionScript3 = 8,
        FileAttr_HasMetadata = 0x10
    };
        virtual unsigned int GetVersion() const = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual unsigned int GetSWFFlags() const = 0;
    virtual const char* GetFileURL() const = 0;
};

// src: PDB 1.10.155 (class, bases, members MovieType and pData; its nested load data)
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    enum MovieDataType
    {
        MT_Empty = 0,
        MT_Flash = 1,
        MT_Image = 2
    };
    // src: PDB 1.10.155 (class, base, the members the loader reads)
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, 264>
    {
    public:
        unsigned char unknown010[0x28];
    };
    // src: PDB 1.10.155 (class, base, the members the loader reads)
    class LoadTaskData : public LoadTaskDataBase
    {
    public:
        bool GetResourceHandle(ResourceHandle*, ResourceId) const;
        unsigned char unknown038[0x18];
        MovieHeaderData Header;
        unsigned int FileAttributes;
        unsigned char unknown0d4[0x13c];
    };
    unsigned int GetFileBytes() const { return pData->Header.FileLength; }
    int GetASVersion() const { return (pData->FileAttributes & MovieDef::FileAttr_UseActionScript3) ? 3 : 2; }
    bool GetResourceHandle(ResourceHandle* handle, ResourceId id) const { return pData->GetResourceHandle(handle, id); }
    unsigned char unknown028[0x10];
    MovieDataType MovieType;
    Ptr<LoadTaskData> pData;
};

// src: PDB 1.10.155 (class, the resources of a movie definition, as one gap)
class ResourceBinding
{
public:
    MemoryHeap* pHeap;
    unsigned char unknown008[0x48];
};

// src: PDB 1.10.155 (class, base, the members after the resource binding)
class MovieDefImpl : public MovieDef
{
public:
    // src: PDB 1.10.155 (class, base, members pDataDef, LoadFlags and ResourceBinding)
    class BindTaskData : public RefCountBase<BindTaskData, 2>
    {
    public:
        MemoryHeap* pHeap;
        Ptr<MovieDataDef> pDataDef;
        MovieDefImpl* pDefImpl_Unsafe;
        unsigned int LoadFlags;
        GFx::ResourceBinding ResourceBinding;
    };
    MovieDataDef* GetDataDef() const { return pBindData->pDataDef; }
    unsigned int GetLoadFlags() const { return pBindData->LoadFlags; }
    unsigned int GetFileBytes() const { return GetDataDef()->GetFileBytes(); }
    GFx::ResourceBinding& GetResourceBinding() { return pBindData->ResourceBinding; }
    unsigned char unknown020[0x18];
    Ptr<BindTaskData> pBindData;
};

class LoadQueueEntry;

// src: PDB 1.10.155 (class, base, the members pBindStates, pLog and pImageFileHandlerRegistry and their accessors)
class LoadStates : public RefCountBase<LoadStates, 2>
{
public:
    Log* GetLog() const { return pLog ? pLog->GetLog() : 0; }
    LogState* GetLogState() const { return pLog; }
    FileOpener* GetFileOpener() const { return pBindStates->pFileOpener; }
    ImageFileHandlerRegistry* GetImageFileHandlerRegistry() const { return pImageFileHandlerRegistry; }
    File* OpenFile(const char*, unsigned = 0);
    void BuildURL(String*, const URLBuilder::LocationInfo&) const;
    Ptr<MovieDefBindStates> pBindStates;
    Ptr<LogState> pLog;
    unsigned char unknown020[0x18];
    Ptr<ImageFileHandlerRegistry> pImageFileHandlerRegistry;
    unsigned char unknown040[0x50];
};

// the image creator's accessor is out of line and has no name in the shared map
// src: PC_PDB_2019 Scaleform_GFx_LoadStates_GetImageCreator (no map name; PDB 1.10.155: LoadStates::GetImageCreator() const)
ImageCreator* Scaleform_GFx_LoadStates_GetImageCreator(const LoadStates* self);

// src: PDB 1.10.155 (class, bases, the loading entry points)
class LoaderImpl : public RefCountBase<LoaderImpl, 2>, public StateBag, public LogBase<LoaderImpl>
{
public:
    struct LoadStackItem;
    static bool IsProtocolImage(const String&, bool*, bool* = 0);
    static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const URLBuilder::LocationInfo&, unsigned, LoadStackItem* = 0, size_t = 0);
    static MovieDefImpl* CreateMovie_LoadState(LoadStates*, const ArrayPOD<UByte, 2, ArrayDefaultPolicy>&, unsigned, LoadStackItem* = 0, size_t = 0);
    unsigned char unknown020[0x58];
};

// src: PDB 1.10.155 (class, base, the members Type, URL, QuietOpen and Canceled)
class LoadQueueEntry : public NewOverrideBase<327>
{
public:
    enum LoadType
    {
        LT_LoadMovie = 0,
        LT_UnloadMovie = 1,
        LT_LoadLevel = 2,
        LT_UnloadLevel = 3,
        LT_LoadXML = 8,
        LT_LoadCSS = 0x10,
        LT_LoadText = 4,
        LT_LoadBinary = 0x20
    };
    enum LoadTypeFlags
    {
        LTF_None = 0,
        LTF_UnloadFlag = 1,
        LTF_LevelFlag = 2,
        LTF_VarsFlag = 4,
        LTF_XMLFlag = 8,
        LTF_CSSFlag = 0x10,
        LTF_BinaryFlag = 0x20
    };
    enum LoadMethod
    {
        LM_None = 0,
        LM_Get = 1,
        LM_Post = 2
    };
    virtual ~LoadQueueEntry();
    LoadQueueEntry* pNext;
    LoadType Type;
    LoadMethod Method;
    String URL;
    unsigned long EntryTime;
    bool QuietOpen;
    bool Canceled;
};

// src: PDB 1.10.155 (class, base, the log and message functions)
// the base of the interface to the script machine
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
        virtual AvmInteractiveObjBase* ToAvmInteractiveObjBase() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual AvmDisplayObjContainerBase* ToAvmDispContainerBase() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
};

// src: PDB 1.10.155 (class, base)
class AvmInteractiveObjBase : public AvmDisplayObjBase
{
public:
        virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
};

// src: PDB 1.10.155 (class, base)
class AvmDisplayObjContainerBase : public AvmInteractiveObjBase
{
};

// src: PDB 1.10.155 (class, base)
class AvmSpriteBase : public AvmDisplayObjContainerBase
{
};

// src: PDB 1.10.155 (class, bases, members and the slots up to SetFOV and OnEventLoad)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>, public LogBase<DisplayObjectBase>
{
public:
        virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknownVirtual020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void SetFOV(double);
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual MovieDefImpl* GetResourceMovieDef() const;
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void OnEventLoad();
    AvmDisplayObjBase* GetAvmObjImpl();
    unsigned char unknown020[0x4a];
    unsigned short Flags;
    unsigned char BlendMode;
    unsigned char AvmObjOffset;
    unsigned char unknown06e[2];
};

// written after the Scaleform GFx 4.3 source: the library defines this accessor outside the class, forced inline
__forceinline AvmDisplayObjBase* DisplayObjectBase::GetAvmObjImpl()
{
    return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned int*>(this) + AvmObjOffset);
}

// src: PDB 1.10.155 (class, base, the flags and the timeline object flag)
class DisplayObject : public DisplayObjectBase
{
public:
    enum FlagMasks
    {
        Mask_TimelineObject = 1,
        Mask_InstanceBasedName = 2,
        Mask_UsedAsMask = 4,
        Mask_AcceptAnimMoves = 8,
        Mask_ContinueAnimation = 0x10,
        Mask_ExecutionAborted = 0x20
    };
    void SetTimelineObjectFlag(bool on) { (on) ? Flags |= Mask_TimelineObject : Flags &= (~Mask_TimelineObject); }
    unsigned char unknown070[0x18];
    unsigned short Flags;
    unsigned char unknown08a[6];
};

// src: PDB 1.10.155 (class, base, the members and the play list)
class InteractiveObject : public DisplayObject
{
public:
    template <class T>
    void ModifyOptimizedPlayListLocal();
    unsigned char unknown090[0x48];
};

// the play list's insertion is out of line and has no name in the shared map
// src: PC_PDB_2019 Scaleform_GFx_InteractiveObject_AddToPlayList (no map name; PDB 1.10.155: InteractiveObject::AddToPlayList())
void Scaleform_GFx_InteractiveObject_AddToPlayList(InteractiveObject* self);

// src: PDB 1.10.155 (class, base, the members of the display list)
class DisplayObjContainer : public InteractiveObject
{
public:
    unsigned char unknown0d8[0x38];
};

// src: PDB 1.10.155 (class, base, the members of the timeline)
class Sprite : public DisplayObjContainer
{
public:
    void SetLoadedSeparately(bool = true);
    unsigned char unknown110[0x30];
};

// src: PDB 1.10.155 (class, base, the members and the vtable slots up to the movie)
class Movie : public RefCountBase<Movie, 327>, public StateBag
{
public:
    Ptr<ASMovieRootBase> pASMovieRoot;
};

String GetUrlStrGfx(const String&);

// src: PDB 1.10.155 (class, base, the members up to the main movie, the heap accessor and CreateImageMovieDef)
class MovieImpl : public Movie
{
public:
    MemoryHeap* GetMovieHeap() const { return pHeap; }
    __forceinline MovieDefImpl* GetMovieDefImpl() const { return pMainMovieDef; }
    InteractiveObject* GetMainContainer() const { return pMainMovie; }
    static bool ReadTextData(String*, File*, int*, bool);
    static bool ReadBinaryData(ArrayPOD<UByte, 2, ArrayDefaultPolicy>*, File*, int*);
    MovieDefImpl* CreateImageMovieDef(ImageResource*, bool, const char*, LoadStates*);
    unsigned char unknown020[0x10];
    Ptr<AmpStats> AdvanceStats;
    unsigned char unknown038[8];
    MemoryHeap* pHeap;
    Ptr<MovieDefImpl> pMainMovieDef;
    InteractiveObject* pMainMovie;
};

// src: PDB 1.10.155 (class, base, the members pMovieImpl, pASSupport and AVMVersion, the slots up to ResolveStickyVariables)
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 327>
{
public:
    virtual ~ASMovieRootBase();
        virtual void SetMovie(MovieImpl*) = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void DoActions() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060() = 0;
    virtual void unknown068() = 0;
    virtual void unknown070() = 0;
    virtual void unknown078() = 0;
    virtual void unknown080() = 0;
    virtual void unknown088() = 0;
    virtual void unknown090() = 0;
    virtual void unknown098() = 0;
    virtual void unknown0a0() = 0;
    virtual void unknown0a8() = 0;
    virtual void unknown0b0() = 0;
    virtual void unknown0b8() = 0;
    virtual void unknown0c0() = 0;
    virtual void unknown0c8() = 0;
    virtual void unknown0d0() = 0;
    virtual void unknown0d8() = 0;
    virtual void unknown0e0() = 0;
    virtual void unknown0e8() = 0;
    virtual void unknown0f0() = 0;
    virtual void unknown0f8() = 0;
    virtual void unknown100() = 0;
    virtual void unknown108() = 0;
    virtual void unknown110() = 0;
    virtual void unknown118() = 0;
    virtual void ProcessLoadQueueEntry(LoadQueueEntry*, LoadStates*) = 0;
    virtual void unknown128() = 0;
    virtual void unknown130() = 0;
    virtual void unknown138() = 0;
    virtual void ResolveStickyVariables(InteractiveObject*) = 0;
    __forceinline MovieImpl* GetMovieImpl() const { return pMovieImpl; }
    __forceinline ASSupport* GetASSupport() const { return pASSupport; }
    MovieImpl* pMovieImpl;
    Ptr<ASSupport> pASSupport;
    unsigned char AVMVersion;
};

// src: PDB 1.10.155 (class, base, the creation of a character instance)
class ASSupport : public State
{
public:
    virtual ~ASSupport();
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl*, const CharacterCreateInfo&, InteractiveObject*, ResourceId, CharacterDef::CharacterDefType) = 0;
};

class EventId;

// src: PDB 1.10.155 (class, base, the listener interface and its slots)
class KeyboardState : public RefCountBase<KeyboardState, 2>
{
public:
    class IListener
    {
    public:
        virtual ~IListener();
        virtual void OnKeyDown(InteractiveObject*, const EventId&, int) = 0;
        virtual void OnKeyUp(InteractiveObject*, const EventId&, int) = 0;
        virtual void Update(const EventId&) = 0;
    };
};

namespace AS3
{
class ASRefCountCollector;

// src: PDB 1.10.155 (class template RefCountCollector, the collector base, as declared; class template RefCountBaseGC, base, member RefCount, the first three virtual slots, AddRef, Release, ReleaseInternal); the reference count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals, the PDB lacks the enumerators)
template <int Id>
class RefCountCollector : public RefCountBase<RefCountCollector<Id>, Id>
{
    unsigned char unknown010[0x98];
};

template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
    enum States
    {
        State_InUse = 0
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
    void Release() const
    {
        if (IsRefCntZero())
            return;
        Decrement();
        ReleaseInternal();
    }

private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    void Decrement() const { --RefCount; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;
    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignment, GetPtr, the conversion to a pointer, AddRef, Release); a pointer with its low bit set holds no reference
template <class T>
class SPtr
{
public:
    SPtr(T* raw = 0) : pObject(raw) { AddRef(); }
    SPtr(const SPtr<T>& other) : pObject(other.pObject) { AddRef(); }
    ~SPtr() { Release(); }
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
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
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* pObject;
};

// src: PDB 1.10.155 (class, base, the members up to the user data holder)
class Object : public GASRefCountBase
{
public:
    unsigned char unknown028[0x18];
};

// src: PDB 1.10.155 (class, base)
class Instance : public Object
{
};

// src: PDB 1.10.155 (class, base, the forced collection)
class ASRefCountCollector : public RefCountCollector<328>
{
public:
    void ForceCollect(AmpStats*, unsigned = 0);
};

// src: PDB 1.10.155 (class, base, the members up to the garbage collector's guard)
class VM : public NewOverrideBase<329>
{
public:
    // src: PDB 1.10.155 (class, member GC)
    class GCGuard
    {
    public:
        ASRefCountCollector& GC;
        ASRefCountCollector& GetGC() const { return GC; }
    };
    virtual ~VM();
    ASRefCountCollector& GetGC() const { return GC.GetGC(); }
    unsigned char unknown008[0x10];
    GCGuard GC;
};

// src: PDB 1.10.155 (class, base)
class ASVM : public VM
{
};

// src: PDB 1.10.155 (class, base, the enable switch of the application domains)
class VMAppDomain : public GASRefCountBase
{
public:
    static bool IsEnabled() { return Scaleform_GFx_AS3_VMAppDomain_Enabled; }
    static bool Scaleform_GFx_AS3_VMAppDomain_Enabled;   // VMAppDomain::Enabled (src: PDB 1.10.155; no map name)
};

// src: PDB 1.10.155 (class, base, the callbacks of a loading object)
class NotifyLoadInitC : public RefCountBase<NotifyLoadInitC, 2>
{
public:
        virtual void OpenEventCallback() = 0;
    virtual void InitEventCallback() = 0;
    virtual void ErrorEventCallback() = 0;
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public Instance
{
};
}

namespace fl_events
{
// src: PDB 1.10.155 (class, base, the members as one gap)
class EventDispatcher : public fl::Object
{
public:
    unsigned char unknown040[0x18];
};
}

namespace fl_display
{
class LoaderInfo;
class Loader;

// src: PDB 1.10.155 (class, base, the members pLoaderInfo, pDispObj and pReleaseProxy, SetLoaderInfo)
class DisplayObject : public fl_events::EventDispatcher
{
public:
    void SetLoaderInfo(const Loader&);
    unsigned char unknown058[8];
    Ptr<GFx::DisplayObject> pDispObj;
    unsigned char unknown068[8];
};

// src: PDB 1.10.155 (class, base, one member)
class InteractiveObject : public DisplayObject
{
public:
    unsigned char unknown070[8];
};

// src: PDB 1.10.155 (class, base, the accessor of the container behind the object)
class DisplayObjectContainer : public InteractiveObject
{
public:
    GFx::DisplayObjContainer* GetDisplayObjContainer() const { return static_cast<GFx::DisplayObjContainer*>(pDispObj.GetPtr()); }
};

// src: PDB 1.10.155 (class, base, the member pContentLoaderInfo and the events of the loader)
class Loader : public DisplayObjectContainer
{
public:
    LoaderInfo* GetContentLoaderInfo() const;
    void ExecuteOpenEvent();
    void ExecuteErrorEvent(const char*);
    void ExecuteProgressEvent(unsigned __int64, unsigned __int64);
    void ExecuteInitEvent(GFx::DisplayObject*);
    void ExecuteCompleteEvent();
    void QueueInitEvent(GFx::DisplayObject*, Ptr<NotifyLoadInitC>);
    void QueueCompleteEvent();
    unsigned char unknown078[8];
};
}

namespace fl_system
{
// src: PDB 1.10.155 (class, base, the member VMDomain and its accessor)
class ApplicationDomain : public fl::Object
{
public:
    VMAppDomain& GetAppDomain() const { return *VMDomain; }
    SPtr<VMAppDomain> VMDomain;
};
}

namespace fl_display
{
// src: PDB 1.10.155 (class, base, the accessor of the application domain)
class LoaderInfo : public fl_events::EventDispatcher
{
public:
    SPtr<fl_system::ApplicationDomain> applicationDomainGet();
};
}

namespace fl_net
{
// src: PDB 1.10.155 (class, base, the loading functions)
class URLLoader : public fl_events::EventDispatcher
{
public:
    bool IsLoadingVariables() const;
    bool IsLoadingText() const;
    void ExecuteErrorEvent(const char*);
    void SetVariablesDataString(const char*);
    void SetTextString(const char*);
    void SetBinaryData(const ArrayPOD<UByte, 2, ArrayDefaultPolicy>&);
    void ExecuteOpenEvent();
    void ExecuteProgressEvent(unsigned long, unsigned long);
    void ExecuteCompleteEvent();
};

// the binary-format test is out of line and has no name in the shared map
// src: PC_PDB_2019 Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingBinary (no map name; PDB 1.10.155: URLLoader::IsLoadingBinary() const)
bool Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingBinary(const URLLoader* self);
}
}

// src: PDB 1.10.155 (class, base, the members mLoader, mURLLoader, mBytes and NotifyLoadInitCInterface)
class LoadQueueEntry : public GFx::LoadQueueEntry
{
public:
    SPtr<Instances::fl_display::Loader> mLoader;
    SPtr<Instances::fl_net::URLLoader> mURLLoader;
    unsigned char unknown038[8];
    AutoPtr<ArrayPOD<UByte, 2, ArrayDefaultPolicy> > mBytes;
    Ptr<NotifyLoadInitC> NotifyLoadInitCInterface;
    bool FirstExec;
};

// src: PDB 1.10.155 (class, bases, the members of the script interface of a display object)
class AvmDisplayObj : public NewOverrideBase<323>, public AvmDisplayObjBase
{
public:
        virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    bool CreateASInstanceNoCtor();
    unsigned int CallCtor(bool);
    void SetAppDomain(VMAppDomain&);
    bool HasAS3Obj() const { return pAS3RawPtr || pAS3CollectiblePtr.GetPtr(); }
    Instances::fl_display::DisplayObject* GetAS3Obj() const;
    SPtr<Instances::fl_display::DisplayObject> pAS3CollectiblePtr;
    Instances::fl_display::DisplayObject* pAS3RawPtr;
    GFx::DisplayObject* pDispObj;
    const char* pClassName;
    VMAppDomain* AppDomain;
    unsigned char Flags;
};

// written after the Scaleform GFx 4.3 source: the library defines this accessor outside the class, forced inline
__forceinline Instances::fl_display::DisplayObject* AvmDisplayObj::GetAS3Obj() const
{
    union
    {
        unsigned __int64 v;
        Instances::fl_display::DisplayObject* p;
    } u;
    u.p = pAS3RawPtr ? pAS3RawPtr : pAS3CollectiblePtr.GetPtr();
    if (u.v & 1)
        u.v -= 1;
    return u.p;
}

// src: PDB 1.10.155 (class, bases, the members of the interactive script interface)
class AvmInteractiveObj : public AvmDisplayObj, public AvmInteractiveObjBase
{
public:
        virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    unsigned char MouseOverCnt;
    unsigned char Flags;
};

// src: PDB 1.10.155 (class, bases, the adding of a child and the slots up to ExecuteInitActionFrameTags)
class AvmDisplayObjContainer : public AvmInteractiveObj, public AvmDisplayObjContainerBase
{
public:
        virtual void unknown0d0();
    virtual void ExecuteInitActionFrameTags(unsigned int);
    virtual void unknown0e0();
    virtual void unknown0e8();
    void AddChild(DisplayObjectBase*);
};

// src: PDB 1.10.155 (class, bases)
class AvmSprite : public AvmDisplayObjContainer, public AvmSpriteBase
{
public:
    unsigned char unknown058[0x10];
    unsigned char Flags;
};

// src: PDB 1.10.155 (class, bases, the member pDefImpl and pImage, SetImage)
class AvmBitmap : public GFx::DisplayObject, public AvmDisplayObj
{
public:
    void SetImage(ImageResource*);
    Ptr<MovieDefImpl> pDefImpl;
    Ptr<ImageResource> pImage;
};

// the library's conversions from a display object to its script interface (null stays null); the library declares them forced inline, written as the plain keyword
__forceinline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* obj)
{
    if (!obj)
        return 0;
    return static_cast<AvmDisplayObj*>(obj->GetAvmObjImpl());
}

__forceinline AvmDisplayObjContainer* ToAvmDisplayObjContainer(DisplayObjContainer* obj)
{
    if (!obj)
        return 0;
    return static_cast<AvmDisplayObjContainer*>(obj->GetAvmObjImpl()->ToAvmDispContainerBase());
}

__forceinline AvmSprite* ToAvmSprite(InteractiveObject* obj)
{
    return static_cast<AvmSprite*>(static_cast<AvmDisplayObj*>(obj->GetAvmObjImpl()));
}

// src: PDB 1.10.155 (class, the slots of the user interface hooks, the state members)
class FlashUI
{
public:
    enum StateType
    {
        sError = 0,
        sBreakpoint = 1,
        sPreStep = 2,
        sStep = 3
    };
    virtual ~FlashUI();
    virtual void unknown008() = 0;
    virtual bool OnOpCode(unsigned __int64) = 0;
    StateType State;
    bool NeedToCheck;
};

// src: PDB 1.10.155 (class, bases, the members pAVM and the accessors the loader uses, the loading of a queue entry)
class MovieRoot : public ASMovieRootBase, public FlashUI, public KeyboardState::IListener
{
public:
    virtual ~MovieRoot();
    virtual void ProcessLoadQueueEntry(GFx::LoadQueueEntry* pentry, LoadStates* pls);
    void AddLoadedMovieDef(MovieDefImpl* pdef);
    // plain accessors
    ASVM* GetAVM() const { return pAVM.GetPtr(); }
    __forceinline MemoryHeap* GetMovieHeap() const { return pMovieImpl->GetMovieHeap(); }
    DisplayObjContainer* GetMainContainer() const { return static_cast<DisplayObjContainer*>(pMovieImpl->GetMainContainer()); }
    __forceinline MovieDefImpl* GetMovieDefImpl() const { return pMovieImpl->GetMovieDefImpl(); }
    bool GetRootFilePath(String*) const;
    unsigned char unknown040[8];
    AutoPtr<ASVM> pAVM;
};

// @f4-second-body 0x1420ce570
// src: PC_PDB_2019 0x1420ce570 (function name, parameter name)
// written after the Scaleform GFx 4.3 source (the library defines it in the display object's source file)
void AvmDisplayObj::SetAppDomain(VMAppDomain& appDomain)
{
    if (VMAppDomain::IsEnabled())
        AppDomain = &appDomain;
}

// @f4-second-body 0x1420abcb0
// src: PC_PDB_2019 0x1420abcb0 (function name, parameter name)
// written after the Scaleform GFx 4.3 source (the library defines it in the interpreter root's source file)
bool MovieRoot::GetRootFilePath(String* ppath) const
{
    if (!GetMainContainer())
    {
        ppath->Clear();
        return false;
    }
    *ppath = GetMovieDefImpl()->GetFileURL();
    if (!URLBuilder::ExtractFilePath(ppath))
    {
        ppath->Clear();
        return false;
    }
    return true;
}

// src: PC_PDB_2019 0x1420c0320 (function name, parameter names, the locals)
// written after the Scaleform GFx 4.3 source
void MovieRoot::ProcessLoadQueueEntry(GFx::LoadQueueEntry* pentry, LoadStates* pls)
{
    if (pentry->Canceled)
        return;
    LoadQueueEntry& loadEntry = static_cast<LoadQueueEntry&>(*pentry);
    if (pentry->Type & (LoadQueueEntry::LTF_VarsFlag | LoadQueueEntry::LTF_BinaryFlag))
    {
        // loading data through a URL loader
        bool failed = false;
        String data;
        ArrayPOD<UByte, 2, ArrayDefaultPolicy> binaryData;
        int fileLen = 0;
        {
            String rootPath;
            GetRootFilePath(&rootPath);
            URLBuilder::LocationInfo loc(URLBuilder::File_LoadVars, pentry->URL, rootPath);
            String fileName;
            pls->BuildURL(&fileName, loc);
            Ptr<File> openedFile;
            // the library's local for its HTTP-loading path, which this configuration leaves out
            Array<UByte, 2, ArrayDefaultPolicy> httpBytes;
            if (URLBuilder::IsProtocol(fileName))
            {
                // the build has no protocol loading
            }
            else
            {
                openedFile = *pls->OpenFile(fileName.ToCStr());
            }
            if (openedFile)
            {
                if (loadEntry.mURLLoader->IsLoadingVariables())
                    MovieImpl::ReadTextData(&data, openedFile, &fileLen, true);
                else if (loadEntry.mURLLoader->IsLoadingText())
                    MovieImpl::ReadTextData(&data, openedFile, &fileLen, false);
                else if (Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingBinary(loadEntry.mURLLoader))
                    MovieImpl::ReadBinaryData(&binaryData, openedFile, &fileLen);
            }
            else
            {
                char buf[1024];
                SFsprintf(buf, sizeof(buf), "Can't open %s", fileName.ToCStr());
                loadEntry.mURLLoader->ExecuteErrorEvent(buf);
                failed = true;
            }
        }
        if (!failed)
        {
            if (loadEntry.mURLLoader->IsLoadingVariables())
                loadEntry.mURLLoader->SetVariablesDataString(data.ToCStr());
            else if (loadEntry.mURLLoader->IsLoadingText())
                loadEntry.mURLLoader->SetTextString(data.ToCStr());
            else if (Scaleform_GFx_AS3_Instances_fl_net_URLLoader_IsLoadingBinary(loadEntry.mURLLoader))
                loadEntry.mURLLoader->SetBinaryData(binaryData);
            loadEntry.mURLLoader->ExecuteOpenEvent();
            loadEntry.mURLLoader->ExecuteProgressEvent(fileLen, fileLen);
            loadEntry.mURLLoader->ExecuteCompleteEvent();
        }
    }
    else
    {
        // loading a movie or a bitmap through a loader
        String url(pentry->URL), urlStrGfx;
        bool stripped = false;
        LogState* logState = pls->GetLogState();
        Ptr<MovieDefImpl> loadedDef;
        unsigned parentFlags = GetMovieDefImpl()->GetLoadFlags();
        if (GetMainContainer())
            stripped = ((GetMainContainer()->GetResourceMovieDef()->GetSWFFlags() & MovieInfo::SWF_Stripped) != 0);
        // a stripped file may have a stripped loadMovie too, so the gfx file is tried first
        if (stripped)
            urlStrGfx = GetUrlStrGfx(url);
        bool bilinearImage = 0;
        bool protocolImage = LoaderImpl::IsProtocolImage(url, &bilinearImage);
        if (protocolImage)
        {
            ImageCreator* imageMaker = Scaleform_GFx_LoadStates_GetImageCreator(pls);
            if (imageMaker)
            {
                ImageCreateInfo icinfo(ImageCreateInfo::Create_Protocol, GetMovieHeap());
                icinfo.SetStates(pls->GetLog(), pls->GetFileOpener(), pls->GetImageFileHandlerRegistry());
                icinfo.pMovie = GetMovieImpl();
                Ptr<Render::Image> madeImage = *imageMaker->LoadProtocolImage(icinfo, url.ToCStr());
                if (madeImage)
                {
                    Ptr<ImageResource> imageHolder = *new(GetMovieHeap()) ImageResource(madeImage, Resource::Use_Bitmap);
                    if (imageHolder)
                        loadedDef = *pMovieImpl->CreateImageMovieDef(imageHolder, bilinearImage, url.ToCStr(), pls);
                }
                else
                {
                    if (logState)
                        logState->LogScriptWarning("ImageCreator::LoadProtocolImage failed to load image \"%s\"", url.ToCStr());
                    loadEntry.mLoader->ExecuteErrorEvent(url.ToCStr());
                    goto loadDone;
                }
            }
            else
            {
                if (logState)
                    logState->LogScriptWarning("ImageCreator is not installed, failed to load image \"%s\"", url.ToCStr());
                loadEntry.mLoader->ExecuteErrorEvent(url.ToCStr());
            }
        }
        else
        {
            unsigned flagsForLoad = parentFlags | Loader::LoadImageFiles | Loader::LoadWaitCompletion;
            if (pentry->QuietOpen)
                flagsForLoad |= Loader::LoadQuietOpen;
            if (!loadEntry.mBytes.GetPtr())
            {
                String rootPath;
                GetRootFilePath(&rootPath);
                if (urlStrGfx.GetLength() > 0)
                {
                    URLBuilder::LocationInfo loc(URLBuilder::File_LoadMovie, urlStrGfx, rootPath);
                    loadedDef = *LoaderImpl::CreateMovie_LoadState(pls, loc, flagsForLoad);
                }
                if (!loadedDef)
                {
                    URLBuilder::LocationInfo loc(URLBuilder::File_LoadMovie, url, rootPath);
                    loadedDef = *LoaderImpl::CreateMovie_LoadState(pls, loc, flagsForLoad);
                }
            }
            else
            {
                // loading from a byte array
                loadedDef = *LoaderImpl::CreateMovie_LoadState(pls, *loadEntry.mBytes.GetPtr(), flagsForLoad);
            }
            if (loadedDef)
            {
                if (loadedDef->GetVersion() != ~0u && (loadedDef->GetVersion() < 9 || loadedDef->GetDataDef()->GetASVersion() < 3))
                {
                    if (logState && !pentry->QuietOpen)
                        logState->LogScriptWarning("Failed loading SWF \"%s\": ActionScript version mismatch", url.ToCStr());
                    loadEntry.mLoader->ExecuteErrorEvent(url.ToCStr());
                    if (loadEntry.NotifyLoadInitCInterface)
                        loadEntry.NotifyLoadInitCInterface->ErrorEventCallback();
                    loadedDef = NULL;
                    goto loadDone;
                }
            }
            else
            {
                if (logState && !pentry->QuietOpen)
                    logState->LogScriptWarning("Failed loading URL \"%s\"", url.ToCStr());
                loadEntry.mLoader->ExecuteErrorEvent(url.ToCStr());
                if (loadEntry.NotifyLoadInitCInterface)
                    loadEntry.NotifyLoadInitCInterface->ErrorEventCallback();
                goto loadDone;
            }
        }
        if (loadedDef)
            AddLoadedMovieDef(loadedDef);
        loadEntry.mLoader->ExecuteOpenEvent();
        if (loadEntry.NotifyLoadInitCInterface)
            loadEntry.NotifyLoadInitCInterface->OpenEventCallback();
        DisplayObjContainer* container = loadEntry.mLoader->GetDisplayObjContainer();
        ResourceId createId = ResourceId();
        Ptr<GFx::DisplayObject> resultChar;
        if (loadedDef && loadedDef->GetDataDef()->MovieType == MovieDataDef::MT_Image)
        {
            // a bitmap
            CharacterCreateInfo ccinfo(loadedDef->GetDataDef(), loadedDef);
            Ptr<AvmBitmap> bitmapChar = *static_cast<AvmBitmap*>(GetASSupport()->CreateCharacterInstance(GetMovieImpl(), ccinfo, NULL, createId, CharacterDef::Bitmap));
            ResourceHandle rh;
            if (loadedDef->GetDataDef()->GetResourceHandle(&rh, ResourceId(CharacterDef::CharId_ImageMovieDef_ImageResource)))
            {
                Resource* foundRes = rh.GetResource(&loadedDef->GetResourceBinding());
                if (foundRes)
                {
                    if (foundRes->GetResourceType() == Resource::RT_Image)
                        bitmapChar->SetImage(static_cast<ImageResource*>(foundRes));
                }
            }
            ToAvmDisplayObjContainer(container)->AddChild(bitmapChar);
            AvmDisplayObj* bitmapAvm = ToAvmDisplayObj(bitmapChar);
            if (!bitmapAvm->HasAS3Obj())
            {
                if (bitmapAvm->CreateASInstanceNoCtor())
                {
                    bitmapAvm->GetAS3Obj()->SetLoaderInfo(*loadEntry.mLoader);
                    bitmapAvm->CallCtor(true);
                }
            }
            resultChar = bitmapChar;
        }
        else
        {
            // a movie
            Ptr<Sprite> spriteChar;
            createId = ResourceId(0);
            if (loadedDef)
            {
                // everything left over is collected before the new objects are created
                if (GetAVM())
                    GetAVM()->GetGC().ForceCollect(pMovieImpl->AdvanceStats);
                loadEntry.mLoader->ExecuteProgressEvent(loadedDef->GetFileBytes(), loadedDef->GetFileBytes());
                CharacterCreateInfo ccinfo(loadedDef->GetDataDef(), loadedDef);
                spriteChar = *static_cast<Sprite*>(GetASSupport()->CreateCharacterInstance(GetMovieImpl(), ccinfo, NULL, createId, CharacterDef::Sprite));
                spriteChar->SetLoadedSeparately();
                spriteChar->SetTimelineObjectFlag(true);
                spriteChar->OnEventLoad();
                Scaleform_GFx_InteractiveObject_AddToPlayList(spriteChar);
                AvmSprite* spriteAvm = ToAvmSprite(spriteChar);
                if (loadEntry.mLoader)
                {
                    Instances::fl_display::LoaderInfo* contentInfo = loadEntry.mLoader->GetContentLoaderInfo();
                    if (contentInfo != NULL)
                    {
                        SPtr<Instances::fl_system::ApplicationDomain> appDomain = contentInfo->applicationDomainGet();
                        if (appDomain)
                            spriteAvm->SetAppDomain(appDomain->GetAppDomain());
                    }
                }
                spriteAvm->ExecuteInitActionFrameTags(0);
                spriteChar->SetFOV(55.0f);
                if (!spriteAvm->HasAS3Obj())
                {
                    if (spriteAvm->CreateASInstanceNoCtor())
                    {
                        spriteAvm->GetAS3Obj()->SetLoaderInfo(*loadEntry.mLoader);
                        spriteAvm->CallCtor(true);
                    }
                }
                ToAvmDisplayObjContainer(container)->AddChild(spriteChar);
                ResolveStickyVariables(spriteChar);
                spriteChar->ModifyOptimizedPlayListLocal<Sprite>();
            }
            bool spriteMade = (spriteChar.GetPtr() != NULL);
            if (spriteMade)
                DoActions();
            resultChar = spriteChar;
        }
        if (!protocolImage)
        {
            loadEntry.mLoader->QueueInitEvent(resultChar, loadEntry.NotifyLoadInitCInterface);
            loadEntry.mLoader->QueueCompleteEvent();
        }
        else
        {
            // a user protocol generates the events right away
            loadEntry.mLoader->ExecuteInitEvent(resultChar);
            if (loadEntry.NotifyLoadInitCInterface)
                loadEntry.NotifyLoadInitCInterface->InitEventCallback();
            loadEntry.mLoader->ExecuteCompleteEvent();
        }
    }

loadDone:;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ProcessLoadQueueEntry

// @f4 0x1420d68a0  Scaleform/gfx/as3/as3_tracer.cpp:6035
namespace ns_Scaleform_GFx_AS3_Tracer_SubstituteOpCode {
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
// src: PDB 1.10.155 (struct, member StatId, the constructor)
struct AllocInfo
{
    AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

    unsigned int StatId;
};

// src: PDB 1.10.155 (class and its slots up to AllocAutoHeap)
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
    virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*) = 0;
    virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo*) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Free, Realloc, AllocAutoHeap)
class Memory
{
public:
    static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }
    static void* Realloc(void* memory, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(memory, newSize); }

    static void* AllocAutoHeap(const void* addr, size_t size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(addr, size, &info);
    }

    static void* AllocInHeap(MemoryHeap* pheap, size_t size, const AllocInfo& info) { return pheap->Alloc(size, &info); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (struct, member Capacity, the size policy functions)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

    size_t GetMinCapacity() const { return 0; }
    size_t GetGranularity() const { return 4; }
    bool NeverShrinking() const { return 0; }

    size_t GetCapacity() const { return Capacity; }
    void SetCapacity(size_t capacity) { Capacity = capacity; }

private:
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the dynamic-heap allocator base: Alloc takes the heap itself, Free and Realloc go to the global heap)
template <int Tag>
class AllocatorBaseDH
{
public:
    enum { StatId = Tag };

    static void* Alloc(const void* pheap, size_t size, const char*, unsigned)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheap, size, AllocInfo(StatId, 0, 0));
    }

    static void* Realloc(void* p, size_t newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }

    static void Free(void* p) { Memory::Free(p); }
};

// src: PDB 1.10.155 (class template, construction and destruction of movable objects)
template <class ElemT>
class ConstructorMov
{
public:
    static void Construct(void* p) { ::new (p) ElemT; }

    static void Construct(void* p, const ElemT& source) { ::new (p) ElemT(source); }

    static void ConstructArray(void* p, size_t count)
    {
        for (size_t i = 0; i < count; ++i)
            Construct(static_cast<ElemT*>(p) + i);
    }

    static void Destruct(ElemT* p) { p->~ElemT(); }

    static void DestructArray(ElemT* p, size_t count)
    {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~ElemT();
    }

    static bool IsMovable() { return true; }
};

// src: PDB 1.10.155 (class template, construction of plain data: a value is stored by assignment)
template <class ElemT>
class ConstructorPOD
{
public:
    static void Construct(void*) {}
    static void Construct(void* p, const ElemT& source) { *static_cast<ElemT*>(p) = source; }
    static void ConstructArray(void*, size_t) {}
    static void Destruct(ElemT*) {}
    static void DestructArray(ElemT*, size_t) {}
    static bool IsMovable() { return true; }
};

// src: PDB 1.10.155 (struct templates, the allocators over those bases)
template <class ElemT, int Tag>
struct AllocatorDH : AllocatorBaseDH<Tag>, ConstructorMov<ElemT>
{
};

template <class ElemT, int Tag>
struct AllocatorDH_POD : AllocatorBaseDH<Tag>, ConstructorPOD<ElemT>
{
};

// src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy; Reserve and ResizeNoConstruct)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;
    typedef AllocT AllocatorType;
    typedef PolicyT SizePolicyType;

    ArrayDataBase() : Data(0), Size(0), Policy() {}

    ~ArrayDataBase()
    {
        AllocT::DestructArray(Data, Size);
        AllocT::Free(Data);
    }

    size_t GetCapacity() const { return Policy.GetCapacity(); }

    void Reserve(const void* pheapAddr, size_t newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                AllocT::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            size_t gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (AllocT::IsMovable())
                {
                    Data = (ElemT*)AllocT::Realloc(Data, sizeof(ElemT) * newCapacity, "", 0);
                }
                else
                {
                    ElemT* newData = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
                    size_t i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        AllocT::Construct(&newData[i], Data[i]);
                        AllocT::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        AllocT::Destruct(&Data[i]);
                    }
                    AllocT::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;

        if (newSize < oldSize)
        {
            AllocT::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, the array data with a heap pointer)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataDH : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

    ArrayDataDH(MemoryHeap* heap) : BaseType(), pHeap(heap) {}

    void PushBack(const ElemT& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        AllocT::Construct(this->Data + this->Size - 1, val);
    }

    void Resize(size_t newSize)
    {
        size_t oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PopBack(size_t count = 1) { Resize(this->Size - count); }

    const MemoryHeap* pHeap;
};

// src: PDB 1.10.155 (class template, the resizable array over its data)
template <class ArrayDataT>
class ArrayBase
{
public:
    typedef typename ArrayDataT::ValueType ValueType;

    ArrayBase() : Data() {}
    ArrayBase(MemoryHeap* heap) : Data(heap) {}

    size_t GetSize() const { return Data.Size; }

    void Clear() { Data.Resize(0); }

    void Resize(size_t newSize) { Data.Resize(newSize); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ValueType& Back() { return Data.Data[Data.Size - 1]; }
    const ValueType& Back() const { return Data.Data[Data.Size - 1]; }

    ValueType Pop()
    {
        ValueType t = Back();
        PopBack();
        return t;
    }

    void PopBack(size_t count = 1) { Data.PopBack(count); }

    ValueType& operator[](size_t index) { return Data.Data[index]; }
    const ValueType& operator[](size_t index) const { return Data.Data[index]; }

    ArrayDataT Data;
};

template <class ElemT, int Tag, class PolicyT>
class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
{
public:
    ArrayDH(MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >(heap) {}
};

template <class ElemT, int Tag, class PolicyT>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH_POD<ElemT, Tag>, PolicyT> >
{
public:
    ArrayDH_POD(MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH_POD<ElemT, Tag>, PolicyT> >(heap) {}
};

template <int Tag>
class AllocatorBaseLH
{
public:
    enum { StatId = Tag };

    static void* Alloc(const void* pheapAddr, size_t size, const char*, unsigned)
    {
        return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(StatId, 0, 0));
    }

    static void* Realloc(void* p, size_t newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }

    static void Free(void* p) { Memory::Free(p); }
};

// src: PDB 1.10.155 (struct template, the general array data: the heap is the array's own address)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

    void Resize(size_t newSize)
    {
        size_t oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const ElemT& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        AllocT::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ElemT, int Tag>
struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<ElemT>
{
};

template <class ElemT, int Tag>
struct AllocatorLH_POD : AllocatorBaseLH<Tag>, ConstructorPOD<ElemT>
{
};

// src: PDB 1.10.155 (class template, the array of movable objects in the global heap)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
{
};

template <class ElemT, int Tag, class PolicyT>
class ArrayLH_POD : public ArrayBase<ArrayData<ElemT, AllocatorLH_POD<ElemT, Tag>, PolicyT> >
{
};

// src: PDB 1.10.155 (class template, members pData and BitsCount, Set, Clear and IsSet)
template <class AllocT>
class FixedBitSetBase
{
public:
    void Set(unsigned bitIndex) { pData[bitIndex >> 3] |= (1 << (bitIndex & 7)); }

    void Set(unsigned bitIndex, bool st) { (st) ? Set(bitIndex) : Clear(bitIndex); }

    void Clear(unsigned bitIndex) { pData[bitIndex >> 3] &= ~(1 << (bitIndex & 7)); }

    bool IsSet(unsigned bitIndex) const { return (pData[bitIndex >> 3] & (1 << (bitIndex & 7))) != 0; }

protected:
    unsigned char* pData;
    unsigned BitsCount;
};

// src: PDB 1.10.155 (class template, base)
template <int Tag>
class FixedBitSetDH : public FixedBitSetBase<AllocatorDH<unsigned char, Tag> >
{
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignments, GetPtr)
template <class T>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(T* p)
    {
        if (p)
            p->AddRef();
        pObject = p;
    }
    Ptr(const Ptr<T>& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    const Ptr<T>& operator=(T* p)
    {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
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

// src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode, the string creators;
// CreateConstStringNode stays out of line)
class ASString;

class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

    ASString CreateEmptyString();
    ASString CreateConstString(const char* str);
    ASStringNode* CreateConstStringNode(const char* str, size_t length, unsigned long flags);

private:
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

// src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->pManager; }
    bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
};

// src: PDB 1.10.155 (class, base, the constructor from a node, the destructor)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

// src: PDB 1.10.155 (the string manager's creators over the built-in string manager's string manager)
inline ASString ASStringManager::CreateEmptyString() { return ASString(&EmptyStringNode); }

inline ASString ASStringManager::CreateConstString(const char* str)
{
    return ASString(CreateConstStringNode(str, strlen(str), 0));
}

namespace AS3
{
template <int Id>
class RefCountCollector;

struct TypeInfo;
extern const TypeInfo Scaleform_GFx_AS3_fl_VerifyErrorTI;   // the verify error's type info (src: PDB 1.10.155)

class Class;
class Object;
class Traits;
class SlotInfo;
class VM;
class VMAppDomain;
class VMFile;
struct ThunkInfo;
class CheckResult;

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits;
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

    void Release() const
    {
        if (IsRefCntZero())
            return;

        Decrement();
        ReleaseInternal();
    }

private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    void Decrement() const { --RefCount; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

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

// src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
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

// src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
// GetPtr, AddRef, Release): a pointer with its low bit set holds no reference
template <class T>
class SPtr
{
public:
    SPtr(T* p = 0) : pObject(p) { AddRef(); }
    ~SPtr() { Release(); }

    SPtr& SetPtr(T* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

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
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

// src: PDB 1.10.155 (class, base)
class Object : public GASRefCountBase
{
public:
    Traits& GetTraits() const { return *pTraits.GetPtr(); }

    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
// enumerators, TraceNullType, GetKind, SetTraceNullType, SetWith, the reference helpers, AddRef,
// AddRefInternal, Release, ReleaseInternal)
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

    enum TraceNullType
    {
        NotNull = 0,
        Null = 1,
        NullOrNot = 2
    };

    Value() : Flags(0), Bonus() {}

    // the library declares the copy constructor, the tracer constructors, AddRef and Release
    // force-inlined (SF_INLINE)
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }

    __forceinline Value(InstanceTraits::Traits& tr, TraceNullType isNull)
        : Flags(kInstanceTraits)
        , value(tr)
    {
        SetTraceNullType(isNull);
        SetWith(false);
    }

    __forceinline Value(ClassTraits::Traits& tr, TraceNullType isNull)
        : Flags(kClassTraits)
        , value(tr)
    {
        SetTraceNullType(isNull);
        SetWith(false);
    }

    // a vtable index closure's kind carries the index and the traits it belongs to
    Value(long v, const Traits& tr, KindType k)
        : Flags(k)
        , value(v, tr)
    {
    }

    // a number of the machine's integer kind
    __forceinline explicit Value(long v)
        : Flags(kInt)
        , value(v)
    {
    }

    ~Value() { Release(); }

    Value& operator=(const Value& other)
    {
        Assign(other);
        return *this;
    }

    // a copy of another value over this one
    void Assign(const Value& other);

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsString() const { return GetKind() == kString; }
    bool IsArtificialClass() const { return (Flags & 0x400) != 0; }
    const Class& AsClass() const;

    static const Value& GetUndefined();
    CheckResult Convert2NumberInline(double& result) const;
    void SetNumber(double v);

    const Traits& GetTraits() const { return *value.VS._2.pTraits; }

    InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.ITr; }
    ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.CTr; }

    static bool IsString(const KindType k) { return k == kString; }
    static bool IsTraits(const KindType k) { return k == kInstanceTraits || k == kClassTraits; }
    bool IsTraits() const { return IsTraits(GetKind()); }
    static bool IsInt(const KindType k) { return k > kBoolean && k < kNumber; }
    bool IsInt() const { return IsInt(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }

    // a null object or string value
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }

    Object* GetObject() const { return value.VS._1.VObj; }
    ASStringNode* GetStringNode() const { return value.VS._1.VStr; }

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
    union V1U
    {
        long VInt;
        ASStringNode* VStr;
        Object* VObj;
        const ThunkInfo* VThunk;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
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
        VU(long v) { VS._1.VInt = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(long v, const Traits& tr)
        {
            VS._1.VInt = v;
            VS._2.pTraits = &tr;
        }

        double VNumber;
        VStruct VS;
    };

    // the weak-reference bit is 0x200, the with bit 0x100, the null-type field the two bits from bit 5
    // (literals, the PDB lacks the enumerators)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
    void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }
    void SetTraceNullType(TraceNullType v) { Flags = (Flags & ~0x60u) | (static_cast<unsigned long>(v) << 5); }
    void SetWith(bool v) { Flags = (Flags & ~0x100u) | (-static_cast<long>(v) & 0x100); }

    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const
    {
        if (value.VS._1.VObj)
            value.VS._1.VObj->AddRef();
    }

    void AddRefClosure() const
    {
        if (value.VS._2.VObj)
            value.VS._2.VObj->AddRef();
    }

    void AddRefInternal() const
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

    void ReleaseInternal();

    void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
    void ReleaseWeakRef()
    {
        Bonus.pWeakProxy->Release();

        Bonus.pWeakProxy = 0;
        value.VS._1.VObj = 0;
        value.VS._2.VObj = 0;

        SetWeakRef(false);
        SetKind(kUndefined);
    }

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

}
}

namespace GFx
{
namespace AS3
{

class Tracer;
class Class;
class VMAbcFile;

// src: PDB 1.10.155 (class, the index of a slot over the whole traits chain; Get is the stored index)
class AbsoluteIndex
{
public:
    AbsoluteIndex(__int64 ind) : Index(ind) {}

    unsigned long Get() const { return static_cast<unsigned long>(Index); }
    bool IsValid() const { return Index >= 0; }

private:
    __int64 Index;
};

// src: PDB 1.10.155 (class, member Index, the constructor from an absolute index, Get)
class GlobalSlotIndex
{
public:
    explicit GlobalSlotIndex(AbsoluteIndex ind) : Index(ind.Get() + 1) {}

    unsigned long Get() const { return Index; }

private:
    unsigned long Index;
};

// src: PDB 1.10.155 (class, the traits slot table, a gap)
class Slots
{
    unsigned char unknown000[0x30];
};

// src: PDB 1.10.155 (class, base, the parent class and the prototype)
class Class : public Object
{
public:
    const ClassTraits::Traits& GetClassTraits() const;

private:
    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

// src: PDB 1.10.155 (class, the virtual table of a traits: GetValue)
class VTable : public NewOverrideBase<331>
{
public:
    const Value& GetRaw(AbsoluteIndex ind) const { return VTMethods[ind.Get()]; }
    Value GetValue(AbsoluteIndex ind) const;

private:
    Traits* pTraits;
    ArrayLH<Value, 331, ArrayDefaultPolicy> VTMethods;
};

// src: PDB 1.10.155 (enumeration, the builtin kinds of traits; the enumerators the tracer tests)
enum BuiltinTraitsType
{
    Traits_Unknown = 0,
    Traits_Vector_object = 11
};

// src: PDB 1.10.155 (class, bases, the members through TraitsType and the accessors the tracer uses)
class Traits : public GASRefCountBase, public Slots
{
public:
    virtual bool IsGlobal() const;

    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsClassTraits() const { return (Flags & 0x20) != 0; }
    bool IsInstanceTraits() const { return (Flags & 0x20) == 0; }
    bool IsInterface() const { return (Flags & 4) != 0; }

    VTable& GetVT() const;
    VMAppDomain& GetAppDomain() const;
    const Traits* GetParent() const { return pParent.GetPtr(); }

private:
    unsigned char unknown058[0x18];
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    unsigned char unknown07c[0x14];
    SPtr<const Traits> pParent;
    unsigned char unknown098[0x30];
};

namespace InstanceTraits
{
// src: PDB 1.10.155 (class, base)
class Traits : public AS3::Traits
{
private:
    SPtr<Instances::fl::Namespace> Ns;
};

// src: PDB 1.10.155 (classes, base; the class info and the implemented interfaces are a gap)
class CTraits : public Traits
{
private:
    unsigned char unknown0d0[0x20];
};

class Thunk : public CTraits
{
};

class ThunkFunction : public CTraits
{
};

class MethodInd : public CTraits
{
};

class VTableInd : public CTraits
{
};
}

namespace ClassTraits
{
// src: PDB 1.10.155 (class, base, member ITraits, GetInstanceTraits)
class Traits : public AS3::Traits
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.GetPtr(); }

private:
    SPtr<InstanceTraits::Traits> ITraits;
};

// src: PDB 1.10.155 (class, base)
class ClassClass : public Traits
{
};

// src: PDB 1.10.155 (class, base, members ThunkTraits, ThunkFunctionTraits and VTableTraits, the getters)
class Function : public Traits
{
public:
    InstanceTraits::Thunk& GetThunkTraits() const { return *ThunkTraits.GetPtr(); }
    InstanceTraits::ThunkFunction& GetThunkFunctionTraits() const { return *ThunkFunctionTraits.GetPtr(); }
    InstanceTraits::VTableInd& GetVTableTraits() const { return *VTableTraits.GetPtr(); }

private:
    SPtr<InstanceTraits::Thunk> ThunkTraits;
    SPtr<InstanceTraits::ThunkFunction> ThunkFunctionTraits;
    SPtr<InstanceTraits::MethodInd> MethodIndTraits;
    SPtr<InstanceTraits::VTableInd> VTableTraits;
};

// src: PDB 1.10.155 (the traits classes the machine holds)
namespace fl
{
class Object : public Traits
{
};

class Namespace : public Object
{
};

class Boolean : public Object
{
};

class Number : public Object
{
};

class int_ : public Object
{
};

class uint : public Object
{
};

class String : public Object
{
};
}

namespace fl_vec
{
class Vector_int : public fl::Object
{
};

class Vector_uint : public fl::Object
{
};

class Vector_double : public fl::Object
{
};

class Vector_String : public fl::Object
{
};

// src: PDB 1.10.155 (class, base, member EnclosedClassTraits, GetEnclosedClassTraits)
class Vector_object : public fl::Object
{
public:
    const Traits& GetEnclosedClassTraits() const { return *EnclosedClassTraits.GetPtr(); }

private:
    SPtr<const Traits> EnclosedClassTraits;
};
}
}

inline const Class& Value::AsClass() const { return *static_cast<const Class*>(value.VS._1.VObj); }

inline const ClassTraits::Traits& Class::GetClassTraits() const
{
    return *static_cast<const ClassTraits::Traits*>(pTraits.GetPtr());
}

namespace Abc
{
// src: PDB 1.10.155 (enumeration, the multiname kind and its bits)
enum MultinameKind
{
    MN_QName = 0,
    MN_RTQName = 1,
    MN_Invalid = 0x20
};

enum MultinameKindBits
{
    MN_NS_Mask = 3,
    MN_NS_Qualified = 0,
    MN_NS_Runtime = 1,
    MN_NS_Multi = 2,
    MN_NameLate = 4,
    MN_Attr = 8
};

class Multiname;

// src: PDB 1.10.155 (class, the OpCode enumeration and the enumerators the tracer's property reads use)
class Code
{
public:
    enum OpCode
    {
        op_nop = 2,
        op_getsuper = 4,
        op_setsuper = 5,
        op_kill = 8,
        op_pushnull = 0x20,
        op_pushundefined = 0x21,
        op_pop = 0x29,
        op_swap = 0x2b,
        op_construct = 0x42,
        op_callmethod = 0x43,
        op_callsuper = 0x45,
        op_callproperty = 0x46,
        op_constructprop = 0x4a,
        op_callproplex = 0x4c,
        op_callsupervoid = 0x4e,
        op_callpropvoid = 0x4f,
        op_findpropstrict = 0x5d,
        op_findproperty = 0x5e,
        op_getlex = 0x60,
        op_setproperty = 0x61,
        op_getlocal = 0x62,
        op_getglobalscope = 0x64,
        op_getproperty = 0x66,
        op_initproperty = 0x68,
        op_getslot = 0x6c,
        op_setslot = 0x6d,
        op_getglobalslot = 0x6e,
        op_setglobalslot = 0x6f,
        op_convert_s = 0x70,
        op_convert_i = 0x73,
        op_convert_u = 0x74,
        op_convert_d = 0x75,
        op_convert_b = 0x76,
        op_add_ti = 0x79,
        op_add_td = 0x7c,
        op_coerce = 0x80,
        op_coerce_a = 0x82,
        op_coerce_s = 0x85,
        op_astypelate = 0x87,
        op_add_d = 0x9b,
        op_add = 0xa0,
        op_getabsslot = 0xb6,
        op_callsupermethod = 0xb9,
        op_callgetter = 0xba,
        op_callsupergetter = 0xbb,
        op_callobject = 0xce,
        op_getlocal0 = 0xd0,
        op_getlocal1 = 0xd1,
        op_getlocal2 = 0xd2,
        op_getlocal3 = 0xd3
    };
};
}

// src: PDB 1.10.155 (class, members Kind, Obj and Name, the copy constructor, the kind tests)
class Multiname
{
public:
    Multiname(const Multiname& other);
    Multiname(VMFile& file, const Abc::Multiname& mn);

    Abc::MultinameKind GetKind() const { return Kind; }
    Abc::MultinameKindBits getNamespaceBits() const { return static_cast<Abc::MultinameKindBits>(Kind & Abc::MN_NS_Mask); }
    bool IsNameLate() const { return (GetKind() & Abc::MN_NameLate) != 0; }
    bool IsAttr() const { return (GetKind() & Abc::MN_Attr) != 0; }

    bool IsQName() const
    {
        const Abc::MultinameKindBits bits = getNamespaceBits();

        return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
    }

    bool IsRunTime() const { return getNamespaceBits() == Abc::MN_NS_Runtime || IsNameLate(); }
    bool IsAnyNamespace() const { return IsQName() && Obj.GetPtr() == 0; }
    const Value& GetName() const { return Name; }

private:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

namespace Abc
{
// src: PDB 1.10.155 (typedef TCodeOffset)
typedef unsigned __int64 TCodeOffset;

// src: PDB 1.10.155 (function templates Read8 and ReadU30 over the code's element type)
template <typename T>
int Read8(const T* data, TCodeOffset& cp);
template <typename T>
int ReadU30(const T* data, TCodeOffset& cp);

template <>
inline int Read8<unsigned char>(const unsigned char* data, TCodeOffset& cp)
{
    return data[cp++];
}

template <>
int ReadU30<unsigned char>(const unsigned char* data, TCodeOffset& cp);

// src: PDB 1.10.155 (class, members Ind, NextIndex, NameIndex and Kind)
class Multiname
{
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;
};

// src: PDB 1.10.155 (class, member const_multiname at 0x88, GetMultiname)
class ConstPool
{
public:
    const Multiname& GetMultiname(unsigned __int64 ind) const { return const_multiname[ind]; }

private:
    unsigned char unknown000[0x88];
    ArrayLH<Multiname, 339, ArrayDefaultPolicy> const_multiname;
    unsigned char unknown0a0[0x18];
};

// src: PDB 1.10.155 (class, member Const_Pool at 0x28, GetConstPool)
class File
{
public:
    const ConstPool& GetConstPool() const { return Const_Pool; }

private:
    unsigned char unknown000[0x28];
    ConstPool Const_Pool;
    unsigned char unknown0e0[0x90];
};

// src: PDB 1.10.155 (struct, member kind, GetType, the Type enumerators)
struct TraitInfo
{
    enum Type
    {
        tSlot = 0,
        tMethod = 1,
        tGetter = 2,
        tSetter = 3,
        tClass = 4,
        tFunction = 5,
        tConst = 6
    };

    Type GetType() const { return static_cast<Type>(kind & 0xf); }

    unsigned char kind;
    unsigned char unknown001[0x2f];
};
}

// src: PDB 1.10.155 (class, the bind types of a slot, the bit field of the first word, IsCode, IsMethod, the
// indexes of the value)
class SlotInfo
{
public:
    enum BindingType
    {
        BT_Unknown = 0,
        BT_ValueArray = 1,
        BT_Value = 2,
        BT_ObjectAS = 3,
        BT_ObjectCpp = 4,
        BT_Boolean = 5,
        BT_Int = 6,
        BT_UInt = 7,
        BT_Number = 8,
        BT_String = 9,
        BT_ConstChar = 10,
        BT_Code = 11,
        BT_Get = 12,
        BT_Set = 13,
        BT_GetSet = 14
    };

    BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
    bool IsCode() const { return GetBindingType() > BT_ConstChar; }
    bool IsMethod() const { return GetBindingType() == BT_Code; }

    bool IsGetter() const
    {
        const BindingType bt = GetBindingType();
        return bt == BT_Get || bt == BT_GetSet;
    }
    long GetValueInd() const { return ValueInd; }
    AbsoluteIndex GetAValueInd() const { return AbsoluteIndex(ValueInd); }

    // classes live in a global object as value arrays, or are declared as class traits
    bool IsClass() const { return BindType == BT_ValueArray || (TI && TI->GetType() == Abc::TraitInfo::tClass); }
    bool IsClassType() const;
    const ClassTraits::Traits* GetDataType(VM& vm) const;

private:
    long ReadOnly : 2;
    long DontEnum : 2;
    long DontDelete : 2;
    long Internal : 2;
    long CppBinding : 2;
    long BindType : 5;
    long ValueInd : 17;
    long Padding01;
    unsigned char unknown008[0x18];
    const Abc::TraitInfo* TI;
};

// src: PDB 1.10.155 (class, members pFile and the gaps)
class CallFrame
{
public:
    VMAbcFile& GetFile() const { return *pFile; }
    const Traits& GetOriginationTraits() const { return *OriginationTraits; }

private:
    unsigned char unknown000[0x28];
    VMAbcFile* pFile;
    unsigned char unknown030[0x10];
    const Traits* OriginationTraits;
    unsigned char unknown048[0x40];
};

namespace TR
{
class State;
}

// src: PDB 1.10.155 (class, member VMRef, GetVM)
class VMFile : public GASRefCountBase
{
public:
    VMAppDomain& GetAppDomain() const { return *AppDomain.GetPtr(); }
    VM& GetVM() const { return VMRef; }

private:
    VM& VMRef;
    SPtr<VMAppDomain> AppDomain;
    unsigned char unknown038[0x60];
};

class VMAbcFile : public VMFile
{
public:
    const Abc::File& GetAbcFile() const { return *File.GetPtr(); }
    const Abc::ConstPool& GetConstPool() const { return File->GetConstPool(); }

private:
    Ptr<Abc::File> File;
};

// src: PDB 1.10.155 (class, the nested Error and the machine's traits: the SPtr members the tracer reads
// through, the accessors of the instance traits of each)
class VM
{
    friend class TR::State;
    friend class Tracer;

public:
    enum ErrorID
    {
        eClassNotFoundError = 1014
    };

    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);

    private:
        VM::ErrorID ID;
        ASString Message;
    };

    // the verify error record is a global type info
    void ThrowVerifyError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_VerifyErrorTI); }

    const ClassTraits::Function& GetClassTraitsFunction() const { return *TraitsFunction.GetPtr(); }

    const ClassTraits::ClassClass& GetClassTraitsClassClass() const { return *TraitsClassClass.GetPtr(); }
    const ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject.GetPtr(); }

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);

    InstanceTraits::Traits& GetITraitsObject() const { return TraitsObject->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsBoolean() const { return TraitsBoolean->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsNamespace() const { return TraitsNamespace->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsNull() const { return *TraitsNull.GetPtr(); }
    InstanceTraits::Traits& GetITraitsVoid() const { return *TraitsVoid.GetPtr(); }
    InstanceTraits::Traits& GetITraitsNumber() const { return TraitsNumber->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsSInt() const { return TraitsInt->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsUInt() const { return TraitsUint->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsString() const { return TraitsString->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsVectorSInt() const { return TraitsVector_int->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsVectorUInt() const { return TraitsVector_uint->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsVectorNumber() const { return TraitsVector_Number->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsVectorString() const { return TraitsVector_String->GetInstanceTraits(); }

private:
    InstanceTraits::Traits& GetFunctReturnType(const Value& func, VMAppDomain& domain);
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

    unsigned char unknown000[0x1d0];
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    unsigned char unknown218[0x20];
    SPtr<ClassTraits::fl_vec::Vector_int> TraitsVector_int;
    SPtr<ClassTraits::fl_vec::Vector_uint> TraitsVector_uint;
    SPtr<ClassTraits::fl_vec::Vector_double> TraitsVector_Number;
    SPtr<ClassTraits::fl_vec::Vector_String> TraitsVector_String;
    unsigned char unknown258[0x10];
    SPtr<InstanceTraits::Traits> TraitsNull;
    SPtr<InstanceTraits::Traits> TraitsVoid;
    unsigned char unknown278[0x58];
};

// src: PDB 1.10.155 (class, the result of a call whose failure the caller must see: the constructors, the
// destructor, the conversion to bool)
class CheckResult
{
public:
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result;
};

// src: PDB 1.10.155 (the function that finds a fixed slot of a traits by its multiname)
const SlotInfo* FindFixedSlot(VM& vm, const Traits& tr, const Multiname& mn, unsigned __int64& ind, Object* obj);
const ClassTraits::Traits* FindClassTraits(VM& vm, const Multiname& mn, VMAppDomain& appDomain);

// src: PC_PDB_2019 Scaleform_GFx_AS3_Traits_GetClass_AS3_All_2 (no map name; PDB 1.10.155: Traits::GetClass() const)
const Class& Scaleform_GFx_AS3_Traits_GetClass_AS3_All_2(const Traits* self);

namespace TR
{
// src: PDB 1.10.155 (struct, bases and members the reads use; StackReader, MnReader, ReadMn and ReadMnObject)
class State;

class StackReader
{
public:
    StackReader(VM& vm, State& s) : VMRef(vm), StateRef(s), Num(0) {}

    VM& GetVM() const { return VMRef; }
    State& GetState() const { return StateRef; }

protected:
    void HaveRead(int n) { Num += n; }
    int GetRead() const { return Num; }
    Value PopOpValue();
    void CheckObject(const Value&) const {}
    int Read(Multiname& obj) const;

private:
    VM& VMRef;
    State& StateRef;
    int Num;
};

class MnReader
{
public:
    MnReader(VMAbcFile& file) : File(file) {}

    VMAbcFile& GetFile() const { return File; }
    const Abc::Multiname& GetMultiname(unsigned __int64 ind) const { return GetFile().GetConstPool().GetMultiname(ind); }

private:
    VMAbcFile& File;
};

struct ReadValue : public StackReader
{
    ReadValue(VM& vm, State& s);
    const Value ArgValue;
};

struct ReadValueObject : public ReadValue
{
    ReadValueObject(VM& vm, State& s);
    Value ArgObject;
};

struct ReadMn : public StackReader, public MnReader
{
    ReadMn(VMAbcFile& file, State& s, unsigned long mn_index);
    Multiname ArgMN;
};

struct ReadMnObject : public ReadMn
{
    ReadMnObject(VMAbcFile& file, State& s, unsigned long mn_index);
    ~ReadMnObject();
    const Value ArgObject;
};

struct ReadValueMn : public ReadValue, public MnReader
{
    ReadValueMn(VMAbcFile& file, State& s, unsigned long mn_index);
    Multiname ArgMN;
};

struct ReadValueMnObject : public ReadValueMn
{
    ReadValueMnObject(VMAbcFile& file, State& s, unsigned long mn_index);
    ~ReadValueMnObject();
    const Value ArgObject;
};

struct ReadArgs : public StackReader
{
    ReadArgs(VM& vm, State& s, unsigned long arg_count);
    unsigned int GetCallArgsNum() const { return ArgNum; }

    const unsigned int ArgNum;
    ArrayDH<Value, 2, ArrayDefaultPolicy> CallArgs;
    Value FixedArr[8];
};

struct ReadArgsMn : public ReadArgs, public MnReader
{
    ReadArgsMn(VMAbcFile& file, State& s, unsigned long arg_count, unsigned long mn_index);
    Multiname ArgMN;
};

struct ReadArgsMnObject : public ReadArgsMn
{
    ReadArgsMnObject(VMAbcFile& file, State& s, unsigned long arg_count, unsigned long mn_index);
    ~ReadArgsMnObject();
    const Value ArgObject;
};

// src: PDB 1.10.155 (class, the operand stack, PushOp, and the two readers of types that only the tracer calls)
class State : public NewOverrideBase<2>
{
    friend class AS3::Tracer;

public:
    const Value& BackOpValue() const { return OpStack.Back(); }
    Value& BackOpValue() { return OpStack.Back(); }
    __forceinline Value PopOpValue() { return OpStack.Pop(); }
    void PushOp(const Value& v) { OpStack.PushBack(v); }
    __forceinline void PushOp(InstanceTraits::Traits& tr, Value::TraceNullType isNull) { OpStack.PushBack(Value(tr, isNull)); }
    __forceinline void PushOp(ClassTraits::Traits& tr, Value::TraceNullType isNull) { OpStack.PushBack(Value(tr, isNull)); }

    void SetRegister(AbsoluteIndex index, const Value& v);
    void ConvertOpTo(InstanceTraits::Traits& tr, Value::TraceNullType isNull);
    void SwapOp();
    void exec_getglobalscope(bool simulate);
    void exec_getslot(unsigned long slot_index, bool simulate);
    void exec_swap(bool simulate);
    void exec_setslot(unsigned long slot_index, bool simulate);

private:
    InstanceTraits::Traits& GetFunctType(const Value& v) const;
    CheckResult GetPropertyType(const Traits& tr, const SlotInfo& si, Value& type) const;

    Tracer& GetTracer() const { return *pTracer; }
    VMAbcFile& GetFile() const;
    VM& GetVM() const;
    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const;

    Tracer* pTracer;
    unsigned char unknown008[0x10];
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    FixedBitSetDH<341> RegistersAlive;
};
}

// src: PDB 1.10.155 (struct, members MaxOpStackSize and OpCode)
struct MethodInfo
{
    unsigned __int64 MaxOpStackSize;
    ArrayLH_POD<unsigned __int64, 338, ArrayDefaultPolicy> OpCode;
    unsigned char unknown020[0x28];
};

// src: PDB 1.10.155 (class, base, members Done, CF and the gaps)
class FlashUI
{
public:
    enum OutputMessageType
    {
        Output_Message = 0,
        Output_Error = 1,
        Output_Warning = 2,
        Output_Action = 3
    };

    enum StateType
    {
        sError = 0,
        sBreakpoint = 1,
        sPreStep = 2,
        sStep = 3
    };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType, const char*) = 0;
    virtual bool OnOpCode(unsigned __int64) = 0;

private:
    StateType State;
    bool NeedToCheck;
};

class Tracer : private FlashUI
{
    friend class TR::State;

public:
    virtual ~Tracer();
    virtual void Output(OutputMessageType, const char*);
    virtual bool OnOpCode(unsigned __int64);

    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const;

    const Traits* GetValueTraits(const Value& v, const bool super_tr = false) const;

    bool IsSIntType(const Value& v) const;
    bool IsUIntType(const Value& v) const;
    bool IsNumberType(const Value& v) const;
    bool IsBooleanType(const Value& v) const;
    bool IsStringType(const Value& v) const;
    bool IsNotObjectType(const Traits* tr) const;
    bool IsNotRefCountedType(const Traits* tr) const;
    bool IsPrimitiveType(const Traits* tr) const;
    bool ValueIsOfType(const Value& value, const ClassTraits::Traits& type) const;
    bool ValueIsOfType(const Value& value, const InstanceTraits::Traits& type) const;

private:
    VMAbcFile& GetFile() const { return CF.GetFile(); }
    VM& GetVM() const { return GetFile().GetVM(); }
    InstanceTraits::Traits& GetObjectType() const { return GetVM().GetITraitsObject(); }
    InstanceTraits::Traits& GetNamespaceType() const { return GetVM().GetITraitsNamespace(); }
    bool IsNamespaceType(const Traits* tr) const { return tr == &GetNamespaceType(); }
    InstanceTraits::Traits& GetBooleanType() const { return GetVM().GetITraitsBoolean(); }
    InstanceTraits::Traits& GetNumberType() const { return GetVM().GetITraitsNumber(); }
    InstanceTraits::Traits& GetSIntType() const { return GetVM().GetITraitsSInt(); }
    InstanceTraits::Traits& GetUIntType() const { return GetVM().GetITraitsUInt(); }
    bool IsNumberType(const Traits* tr) const { return tr == &GetNumberType(); }
    bool IsSIntType(const Traits* tr) const { return tr == &GetSIntType(); }
    bool IsUIntType(const Traits* tr) const { return tr == &GetUIntType(); }
    bool IsNumericType(const Traits* tr) const { return IsSIntType(tr) || IsUIntType(tr) || IsNumberType(tr); }
    InstanceTraits::Traits& GetStringType() const { return GetVM().GetITraitsString(); }
    InstanceTraits::Traits& GetNullType() const { return GetVM().GetITraitsNull(); }
    InstanceTraits::Traits& GetVoidType() const { return GetVM().GetITraitsVoid(); }

    bool IsNotNullableType(const InstanceTraits::Traits* tr) const { return IsNumericType(tr) || tr == &GetBooleanType(); }
    InstanceTraits::Traits& GetClassType() const { return GetVM().GetClassTraitsClassClass().GetInstanceTraits(); }
    const Traits& GetOriginationTraits() const { return CF.GetOriginationTraits(); }

    Abc::Code::OpCode GetNewTopOpCode(unsigned __int64 num = 0) const
    {
        if (NewOpcodePos.GetSize() > num)
            return static_cast<Abc::Code::OpCode>(MI.OpCode[NewOpcodePos[NewOpcodePos.GetSize() - 1 - num]]);

        return Abc::Code::op_nop;
    }
    Abc::Code::OpCode GetNextOrigOpCode(unsigned __int64 bcp) const { return static_cast<Abc::Code::OpCode>(pCode[bcp]); }

    void SkipOrigOpCode(unsigned __int64& opcode_cp, unsigned __int64 new_cp);
    bool SubstituteGetlocal(unsigned __int64& bcp, unsigned __int64 ccp, TR::State& st, int src_reg_num);
    bool EmitSetProperty(const Abc::Code::OpCode opcode, const TR::ReadValueMnObject& args, const int mn_index);
    bool EmitGetProperty(const Abc::Code::OpCode opcode, TR::State& st, const TR::ReadMnObject& args, const int mn_index);
    bool EmitFindProperty(TR::State& st, const int mn_index, bool get_prop, const Abc::Code::OpCode consumer);
    void EmitPopPrevResult(TR::State& st);
    Abc::Code::OpCode GetOrigValueConsumer(unsigned __int64) const;

    bool SubstituteOpCode(const Abc::Code::OpCode opcode, unsigned __int64& bcp, TR::State& st);

    void EmitGetAbsSlot(TR::State& st, const unsigned __int64 index)
    {
        PushNewOpCode(Abc::Code::op_getabsslot, GlobalSlotIndex(AbsoluteIndex(index)).Get());
    }

    void PushNewOpCode(Abc::Code::OpCode opcode);
    void PushNewOpCode(Abc::Code::OpCode opcode, unsigned __int64 arg1);
    void PushNewOpCode(Abc::Code::OpCode opcode, unsigned __int64 arg1, unsigned __int64 arg2);

    bool EmitCall(const Abc::Code::OpCode opcode, TR::State& st, const TR::ReadArgsMnObject& args, const unsigned long mn_index);

    unsigned char unknown010[0x10];
    const CallFrame& CF;
    MethodInfo& MI;
    unsigned __int64 CurrOffset;
    unsigned char unknown038[0x10];
    const unsigned char* pCode;
    unsigned char unknown050[0x18];
    ArrayDH_POD<unsigned __int64, 328, ArrayDefaultPolicy> OrigOpcodePos;
    ArrayDH_POD<unsigned __int64, 328, ArrayDefaultPolicy> NewOpcodePos;
    unsigned char unknown0a8[0x90];
};

inline VMAbcFile& TR::State::GetFile() const { return GetTracer().GetFile(); }
inline VM& TR::State::GetVM() const { return GetTracer().GetVM(); }

namespace TR
{
__forceinline Value StackReader::PopOpValue() { return StateRef.PopOpValue(); }

// The readers' construction, written inline where the unit defines them: each takes its values
// off the operand stack (a value first, then the object a name read needs), and a run-time
// multiname takes what it needs from the stack as well, counted in the reader.
// written after the Scaleform GFx 4.3 source
__forceinline ReadValue::ReadValue(VM& vm, State& s) : StackReader(vm, s), ArgValue(s.PopOpValue()) { HaveRead(1); }

__forceinline ReadValueObject::ReadValueObject(VM& vm, State& s) : ReadValue(vm, s), ArgObject(s.PopOpValue())
{
    HaveRead(1);
    CheckObject(ArgObject);
}

__forceinline ReadMn::ReadMn(VMAbcFile& file, State& s, unsigned long mn_index)
    : StackReader(file.GetVM(), s), MnReader(file), ArgMN(file, GetMultiname(mn_index))
{
    HaveRead(Read(ArgMN));
}

__forceinline ReadMnObject::ReadMnObject(VMAbcFile& file, State& s, unsigned long mn_index) : ReadMn(file, s, mn_index), ArgObject(s.PopOpValue())
{
    HaveRead(1);
    CheckObject(ArgObject);
}

__forceinline ReadValueMn::ReadValueMn(VMAbcFile& file, State& s, unsigned long mn_index)
    : ReadValue(file.GetVM(), s), MnReader(file), ArgMN(file, GetMultiname(mn_index))
{
    HaveRead(Read(ArgMN));
}

__forceinline ReadValueMnObject::ReadValueMnObject(VMAbcFile& file, State& s, unsigned long mn_index)
    : ReadValueMn(file, s, mn_index), ArgObject(s.PopOpValue())
{
    HaveRead(1);
    CheckObject(ArgObject);
}

__forceinline ReadArgsMn::ReadArgsMn(VMAbcFile& file, State& s, unsigned long arg_count, unsigned long mn_index)
    : ReadArgs(file.GetVM(), s, arg_count), MnReader(file), ArgMN(file, GetMultiname(mn_index))
{
    HaveRead(Read(ArgMN));
}

__forceinline ReadArgsMnObject::ReadArgsMnObject(VMAbcFile& file, State& s, unsigned long arg_count, unsigned long mn_index)
    : ReadArgsMn(file, s, arg_count, mn_index), ArgObject(s.PopOpValue())
{
    HaveRead(1);
    CheckObject(ArgObject);
}

// Simulating the two stack operations the global-scope rewrite stands for
__forceinline void State::exec_swap(bool simulate)
{
    if (!simulate)
        GetTracer().PushNewOpCode(Abc::Code::op_swap);

    SwapOp();
}

// Setting a slot, simulated: the value and its object leave the stack
__forceinline void State::exec_setslot(unsigned long slot_index, bool simulate)
{
    if (!simulate)
        GetTracer().PushNewOpCode(Abc::Code::op_setslot, slot_index);

    ReadValueObject args(GetVM(), *this);
}

}
//END readers

//BEGIN 1420ae730
// The traits a traced value stands for (or its parent's when the super traits are asked for); the class
// of classes counts as the plain object class
// src: PC_PDB_2019 0x1420ae730 (function name, parameter names)
// @f4-second-body 0x1420ae730
// written after the Scaleform GFx 4.3 source
const Traits* Tracer::GetValueTraits(const Value& v, const bool super_tr) const
{
    const Traits* traits = 0;

    if (super_tr)
        traits = &GetOriginationTraits();

    if (traits == 0)
    {
        switch (v.GetKind())
        {
        case Value::kUndefined:
            traits = &GetVoidType();
            break;
        case Value::kInstanceTraits:
            traits = &v.GetInstanceTraits();
            break;
        case Value::kClassTraits:
            traits = &v.GetClassTraits();
            break;
        default:
            traits = &GetVM().GetValueTraits(v);
        }

        if (traits && traits == &GetVM().GetClassTraitsClassClass())
            traits = &GetVM().GetClassTraitsObject();
    }

    if (super_tr && traits)
        traits = traits->GetParent();

    return traits;
}
//END 1420ae730

//BEGIN 1420d68a0
// Replacing one original opcode with typed ones the tracer knows the result type of: a coercion the
// stack top already satisfies is dropped and the top is retagged, a property read or call becomes an
// absolute slot operation when the slot is known, the global-scope pairs become global slot
// operations, a construct of a known class becomes a plain construct, and an addition is typed by
// its operands. Anything else keeps the original opcode and this returns false.
// src: PC_PDB_2019 0x1420d68a0 (function name, parameter names)
// written after the Scaleform GFx 4.3 source
bool Tracer::SubstituteOpCode(const Abc::Code::OpCode opcode, unsigned __int64& bcp, TR::State& st)
{
    switch (opcode)
    {
    case Abc::Code::op_kill:
        {
            const int index = Abc::ReadU30(pCode, bcp);

            st.SetRegister(AbsoluteIndex(index), Value::GetUndefined());
            st.RegistersAlive.Clear(index);
            SkipOrigOpCode(bcp, bcp);
        }
        return true;
    case Abc::Code::op_coerce_a:
        {
            Value& v = st.BackOpValue();

            if (IsSIntType(v) || IsUIntType(v))
            {
                PushNewOpCode(Abc::Code::op_convert_d);

                if (v.IsInt())
                {
                    double num;
                    const CheckResult rc = v.Convert2NumberInline(num);

                    if (rc)
                        v.SetNumber(num);
                }
                else
                    st.ConvertOpTo(GetNumberType(), Value::NotNull);
            }
            else
                SkipOrigOpCode(bcp, bcp);
        }
        return true;
    case Abc::Code::op_coerce_s:
        {
            const Value& v = st.BackOpValue();

            if (v.GetKind() == Value::kString)
                return true;

            if (v.IsNull() || IsStringType(v))
            {
                const Value::TraceNullType null = v.IsNull() ? Value::Null : Value::NullOrNot;

                st.ConvertOpTo(GetStringType(), null);
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_coerce:
        {
            unsigned __int64 ccp = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp);
            const Abc::Multiname& mn = GetFile().GetConstPool().GetMultiname(mn_index);
            const Value& value = st.BackOpValue();

            const ClassTraits::Traits* ctr = GetVM().Resolve2ClassTraits(GetFile(), mn);

            if (ctr == 0)
            {
                GetVM().ThrowVerifyError(VM::Error(VM::eClassNotFoundError, GetVM()));

                return true;
            }

            InstanceTraits::Traits& itr = ctr->GetInstanceTraits();

            if (value.IsUndefined() && &itr != &GetClassType() && !IsNotObjectType(&itr) &&
                GetNewTopOpCode() == Abc::Code::op_pushundefined)
            {
                PushNewOpCode(Abc::Code::op_pushnull);
                st.ConvertOpTo(itr, Value::Null);
                SkipOrigOpCode(bcp, ccp);

                return true;
            }

            if (value.IsNull() || ValueIsOfType(value, *ctr))
            {
                Value::TraceNullType null = CanBeNull(itr);

                if (value.IsNull())
                    null = Value::Null;

                st.ConvertOpTo(itr, null);
                SkipOrigOpCode(bcp, ccp);

                return true;
            }

            SkipOrigOpCode(bcp, ccp);
            PushNewOpCode(Abc::Code::op_coerce, mn_index);
            st.ConvertOpTo(itr, Value::NullOrNot);
        }
        return true;
    case Abc::Code::op_getglobalscope:
        {
            unsigned __int64 ccp = bcp;
            const Abc::Code::OpCode next_opcode = static_cast<Abc::Code::OpCode>(Abc::Read8(pCode, ccp));

            if (next_opcode == Abc::Code::op_getslot)
            {
                st.exec_getglobalscope(true);

                const unsigned long slot_index = Abc::ReadU30(pCode, ccp);

                PushNewOpCode(Abc::Code::op_getglobalslot, slot_index);
                st.exec_getslot(slot_index, true);
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
            else if (next_opcode == Abc::Code::op_swap)
            {
                OrigOpcodePos.PushBack(ccp);

                const Abc::Code::OpCode next_opcode2 = static_cast<Abc::Code::OpCode>(Abc::Read8(pCode, ccp));

                if (next_opcode2 == Abc::Code::op_setslot)
                {
                    const unsigned long slot_index = Abc::ReadU30(pCode, ccp);

                    PushNewOpCode(Abc::Code::op_setglobalslot, slot_index);
                    st.exec_getglobalscope(true);
                    st.exec_swap(true);
                    st.exec_setslot(slot_index, true);
                    SkipOrigOpCode(bcp, ccp);

                    return true;
                }

                OrigOpcodePos.PopBack();
            }
        }
        break;
    case Abc::Code::op_getlocal:
        {
            unsigned __int64 ccp = bcp;
            const int reg_num = Abc::ReadU30(pCode, ccp);

            return SubstituteGetlocal(bcp, ccp, st, reg_num);
        }
    case Abc::Code::op_getlocal0:
        return SubstituteGetlocal(bcp, bcp, st, 0);
    case Abc::Code::op_getlocal1:
        return SubstituteGetlocal(bcp, bcp, st, 1);
    case Abc::Code::op_getlocal2:
        return SubstituteGetlocal(bcp, bcp, st, 2);
    case Abc::Code::op_getlocal3:
        return SubstituteGetlocal(bcp, bcp, st, 3);
    case Abc::Code::op_initproperty:
    case Abc::Code::op_setproperty:
    case Abc::Code::op_setsuper:
        {
            unsigned __int64 ccp = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp);

            TR::ReadValueMnObject args(GetFile(), st, mn_index);

            if (EmitSetProperty(opcode, args, mn_index))
            {
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
        }
        break;
    case Abc::Code::op_getproperty:
    case Abc::Code::op_getsuper:
        {
            unsigned __int64 ccp = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp);

            TR::ReadMnObject args(GetFile(), st, mn_index);

            if (EmitGetProperty(opcode, st, args, mn_index))
            {
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
        }
        break;
    case Abc::Code::op_findpropstrict:
        {
            unsigned __int64 ccp0 = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp0);
            unsigned __int64 ccp = ccp0;
            const Abc::Code::OpCode next_opcode = static_cast<Abc::Code::OpCode>(Abc::Read8(pCode, ccp));
            const Abc::Code::OpCode consumer = GetOrigValueConsumer(ccp0);

            if (next_opcode == Abc::Code::op_getproperty)
            {
                Abc::ReadU30(pCode, ccp);

                if (EmitFindProperty(st, mn_index, true, consumer))
                {
                    SkipOrigOpCode(bcp, ccp);

                    return true;
                }
            }
            else if (EmitFindProperty(st, mn_index, false, consumer))
            {
                SkipOrigOpCode(bcp, ccp0);

                return true;
            }
        }
        break;
    case Abc::Code::op_findproperty:
        {
            unsigned __int64 ccp = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp);

            if (EmitFindProperty(st, mn_index, false, Abc::Code::op_nop))
            {
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
        }
        break;
    case Abc::Code::op_getlex:
        {
            unsigned __int64 ccp = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp);

            if (EmitFindProperty(st, mn_index, true, Abc::Code::op_nop))
            {
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
        }
        break;
    case Abc::Code::op_callproplex:
    case Abc::Code::op_callpropvoid:
    case Abc::Code::op_callproperty:
    case Abc::Code::op_callsuper:
    case Abc::Code::op_callsupervoid:
        {
            unsigned __int64 ccp = bcp;
            const unsigned long mn_index = Abc::ReadU30(pCode, ccp);
            const unsigned long arg_count = Abc::ReadU30(pCode, ccp);

            TR::ReadArgsMnObject args(GetFile(), st, arg_count, mn_index);

            if (EmitCall(opcode, st, args, mn_index))
            {
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
        }
        break;
    case Abc::Code::op_constructprop:
        {
            unsigned __int64 ccp = bcp;
            const unsigned long mn_index = Abc::ReadU30(pCode, ccp);
            const unsigned long arg_count = Abc::ReadU30(pCode, ccp);

            TR::ReadArgsMnObject args(GetFile(), st, arg_count, mn_index);

            if (!args.ArgMN.IsRunTime())
            {
                if (args.ArgObject.IsArtificialClass())
                {
                    switch (args.ArgObject.GetKind())
                    {
                    case Value::kClassTraits:
                        PushNewOpCode(Abc::Code::op_construct, arg_count);
                        st.PushOp(args.ArgObject.GetClassTraits().GetInstanceTraits(), Value::NotNull);
                        SkipOrigOpCode(bcp, ccp);

                        return true;
                    case Value::kClass:
                        PushNewOpCode(Abc::Code::op_construct, arg_count);
                        st.PushOp(args.ArgObject.AsClass().GetClassTraits().GetInstanceTraits(), Value::NotNull);
                        SkipOrigOpCode(bcp, ccp);

                        return true;
                    default:
                        break;
                    }
                }
                else if (arg_count == 0)
                {
                    VM& vm = GetVM();
                    const Traits* tr = GetValueTraits(args.ArgObject);
                    unsigned __int64 slot_ind;
                    const SlotInfo* si = FindFixedSlot(vm, *tr, args.ArgMN, slot_ind, 0);

                    if (si)
                    {
                        EmitGetAbsSlot(st, slot_ind);
                        PushNewOpCode(Abc::Code::op_construct, arg_count);

                        {
                            Value type;

                            if (!st.GetPropertyType(*tr, *si, type))
                                return false;

                            st.PushOp(type);
                        }

                        SkipOrigOpCode(bcp, ccp);

                        return true;
                    }
                }
            }

            PushNewOpCode(Abc::Code::op_constructprop, mn_index, arg_count);
            st.PushOp(GetObjectType(), Value::NotNull);
            SkipOrigOpCode(bcp, ccp);

            return true;
        }
    case Abc::Code::op_astypelate:
        {
            const Value class_ = st.PopOpValue();
            InstanceTraits::Traits* itr = 0;

            switch (class_.GetKind())
            {
            case Value::kInstanceTraits:
                itr = &class_.GetInstanceTraits();
                break;
            case Value::kClassTraits:
                itr = &class_.GetClassTraits().GetInstanceTraits();
                break;
            case Value::kClass:
                itr = &class_.AsClass().GetClassTraits().GetInstanceTraits();
                break;
            default:
                break;
            }

            if (itr != 0)
            {
                const Value& value = st.BackOpValue();

                if (value.IsNull() || ValueIsOfType(value, *itr))
                {
                    EmitPopPrevResult(st);
                    SkipOrigOpCode(bcp, bcp);
                    st.ConvertOpTo(*itr, Value::NullOrNot);

                    return true;
                }
                else if (IsNotRefCountedType(itr))
                    itr = &GetObjectType();

                st.ConvertOpTo(*itr, Value::NullOrNot);
            }

            PushNewOpCode(Abc::Code::op_astypelate);

            return true;
        }
    case Abc::Code::op_convert_i:
        {
            const Value& value = st.BackOpValue();

            if (IsSIntType(value))
            {
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_convert_u:
        {
            const Value& value = st.BackOpValue();

            if (IsUIntType(value))
            {
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_convert_d:
        {
            const Value& value = st.BackOpValue();

            if (IsNumberType(value))
            {
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_convert_b:
        {
            const Value& value = st.BackOpValue();

            if (IsBooleanType(value))
            {
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_convert_s:
        {
            const Value& value = st.BackOpValue();

            if (value.IsNull() || IsStringType(value))
            {
                st.ConvertOpTo(GetStringType(), Value::NullOrNot);
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_add:
        {
            const Value _2 = st.PopOpValue();
            const Value _1 = st.PopOpValue();

            const Traits* _1tr = GetValueTraits(_1);
            const Traits* _2tr = GetValueTraits(_2);

            if (_1tr == &GetStringType() || _2tr == &GetStringType())
            {
                PushNewOpCode(Abc::Code::op_add);
                st.PushOp(Value(GetStringType(), Value::NullOrNot));
            }
            else if (IsNumberType(_1) && IsNumberType(_2))
            {
                PushNewOpCode(Abc::Code::op_add_td);
                st.PushOp(Value(GetNumberType(), Value::NotNull));
            }
            else if (GetNextOrigOpCode(bcp) == Abc::Code::op_convert_d)
            {
                PushNewOpCode(Abc::Code::op_add_d);
                SkipOrigOpCode(bcp, bcp + 1);
                st.PushOp(Value(GetNumberType(), Value::NotNull));
            }
            else if (IsSIntType(_1) && IsSIntType(_2))
            {
                PushNewOpCode(Abc::Code::op_add_ti);
                st.PushOp(Value(GetSIntType(), Value::NotNull));
            }
            else
            {
                PushNewOpCode(Abc::Code::op_add);

                if (IsPrimitiveType(_1tr) && IsPrimitiveType(_2tr))
                    st.PushOp(Value(GetNumberType(), Value::NotNull));
                else
                    st.PushOp(Value(GetObjectType(), Value::NullOrNot));
            }

            return true;
        }
    default:
        break;
    }

    return false;
}
//END 1420d68a0

// src: PC_PDB_2019 0x1420b55a0 (function name)
// @f4-second-body 0x1420b55a0
bool Tracer::IsStringType(const Value& v) const
{
    return GetValueTraits(v) == &GetStringType();
}

// src: PC_PDB_2019 0x1420b4430 (function name)
// @f4-second-body 0x1420b4430
bool Tracer::IsNotObjectType(const Traits* tr) const
{
    return IsNumericType(tr) || tr == &GetBooleanType() || tr == &GetVoidType() || tr == &GetStringType();
}

// src: PC_PDB_2019 0x1420c6890 (function name)
// @f4-second-body 0x1420c6890
void Value::ReleaseInternal()
{
    switch (GetKind())
    {
    case kUndefined:
    case kBoolean:
    case kInt:
    case kUInt:
    case kNumber:
    case kThunk:
    case kMethodInd:
    case kVTableInd:
    case kInstanceTraits:
    case kClassTraits:
        break;
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VNs) & 1)
            value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(value.VS._1.VNs) - 1);
        else if (value.VS._1.VNs)
            value.VS._1.VNs->Release();
        break;
    case kObject:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VObj) & 1)
            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._1.VObj) - 1);
        else if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case kClass:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VObj) & 1)
            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._1.VObj) - 1);
        else if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case kFunction:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VObj) & 1)
            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._1.VObj) - 1);
        else if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case kThunkFunction:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VObj) & 1)
            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._1.VObj) - 1);
        else if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case kThunkClosure:
        if (reinterpret_cast<unsigned __int64>(value.VS._2.VObj) & 1)
            value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._2.VObj) - 1);
        else if (value.VS._2.VObj)
            value.VS._2.VObj->Release();
        break;
    case kVTableIndClosure:
        if (reinterpret_cast<unsigned __int64>(value.VS._2.VObj) & 1)
            value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._2.VObj) - 1);
        else if (value.VS._2.VObj)
            value.VS._2.VObj->Release();
        break;
    }
}

// src: PC_PDB_2019 0x1420ae7f0 (function name)
// @f4-second-body 0x1420ae7f0
Traits& VM::GetValueTraits(const Value& v) const
{
    switch (v.GetKind())
    {
    case Value::kBoolean:
        return GetITraitsBoolean();
    case Value::kInt:
        return GetITraitsSInt();
    case Value::kUInt:
        return GetITraitsUInt();
    case Value::kNumber:
        return GetITraitsNumber();
    case Value::kString:
        if (v.GetStringNode())
            return GetITraitsString();
        return GetITraitsObject();
    case Value::kNamespace:
        return GetITraitsNamespace();
    case Value::kObject:
    case Value::kClass:
    case Value::kFunction:
    case Value::kThunkFunction:
        if (v.IsNull())
            return GetITraitsObject();
        return v.GetObject()->GetTraits();
    case Value::kThunk:
    case Value::kThunkClosure:
        return GetClassTraitsFunction().GetThunkTraits();
    case Value::kVTableInd:
    case Value::kVTableIndClosure:
        return GetClassTraitsFunction().GetVTableTraits();
    case Value::kInstanceTraits:
        return v.GetInstanceTraits();
    case Value::kClassTraits:
        return v.GetClassTraits();
    default:
        return GetITraitsVoid();
    }
}

// src: PC_PDB_2019 0x1420aa6c0 (function name)
// @f4-second-body 0x1420aa6c0
CheckResult TR::State::GetPropertyType(const Traits& obj_traits, const SlotInfo& si, Value& type) const
{
    if (si.IsCode() && si.GetAValueInd().IsValid())
    {
        if (si.IsMethod())
        {
            InstanceTraits::Traits& tr = GetFunctType(obj_traits.GetVT().GetValue(si.GetAValueInd()));
            type = Value(tr, CanBeNull(tr));
            return true;
        }
        else
        {
            InstanceTraits::Traits& tr = GetVM().GetFunctReturnType(obj_traits.GetVT().GetRaw(si.GetAValueInd()), GetFile().GetAppDomain());
            type = Value(tr, CanBeNull(tr));
            return true;
        }
    }

    const ClassTraits::Traits* ctr = si.GetDataType(GetVM());
    if (ctr == 0)
    {
        GetVM().ThrowVerifyError(VM::Error(VM::eClassNotFoundError, GetVM()));
        return false;
    }

    if (si.IsClass() || si.IsClassType())
        type = Value(*const_cast<ClassTraits::Traits*>(ctr), Value::NotNull);
    else
    {
        InstanceTraits::Traits& tr = ctr->GetInstanceTraits();
        type = Value(tr, CanBeNull(tr));
    }

    return true;
}

// src: PC_PDB_2019 0x142080fd0 (function name)
// @f4-second-body 0x142080fd0
void Value::Assign(const Value& other)
{
    if (&other != this)
    {
        Release();
        _mm_prefetch(reinterpret_cast<const char*>(&other), _MM_HINT_T1);
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        AddRef();
    }
}

}
}

}
}   // namespace ns_Scaleform_GFx_AS3_Tracer_SubstituteOpCode

// @f4 0x1420de180  Scaleform/gfx/as3/as3_vm.cpp:2806
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_GFx_AS3_VM_exec_callmethod {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (Scaleform_String_InitStruct_vftable) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = Scaleform_String_InitStruct_vftable; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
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
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace InstanceTraits
            {
                class Traits;
            }

            struct ThunkInfo;
            class Traits;
            struct TypeInfo;
            class Value;

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }
                void PopBack();

                Value* pCurrent;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                void exec_callmethod(unsigned long method_index, unsigned long arg_count);
                Traits& GetValueTraits(const Value& v) const;
                bool IsException() const { return HandleException; }
                void ExecuteUnsafe(const Value& func, const Value& _this, unsigned argc, const Value* argv);

            private:
                void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack);
                void ExecuteVTableIndUnsafe(UInt32 ind, const Traits& tr, Value& _this, unsigned argc, const Value* argv);

            public:
                bool CheckObject(const Value& v);
                void ThrowTypeError(const Error& e);

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                InstanceTraits::Traits& GetITraitsNumber() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[5];
                ValueStack OpStack;
                void* unk48[8];
                ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
                bool HandleException;
            };

            class Object;
            class Value;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                        other.AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                        Release();
                }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            Scaleform_Memory_pGlobalHeap->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.VS.VObj1 = 0;
                        value.VS.VObj2 = 0;
                    }
                    else
                        ReleaseInternal();
                }

                Value() : Flags(kUndefined) { Bonus.pWeakProxy = 0; }
                enum PopPickType { PopPick };
                SF_INLINE Value(ValueStack& s, PopPickType) : Flags(s.Top0().Flags), Bonus(s.Top0().Bonus), value(s.Top0().value) { --s.pCurrent; }
                Value(InstanceTraits::Traits& tr) { Bonus.pWeakProxy = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                static const Value& GetUndefined();
                void AssignUnsafe(const Value& other);
                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++(Bonus.pWeakProxy)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = Bonus.pWeakProxy;
                    if (--p->RefCount == 0)
                        Scaleform_Memory_pGlobalHeap->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS.VObj1 == NULL; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                void PickUnsafe(Value& other)
                {
                    _mm_prefetch((const char*)&other, _MM_HINT_T1);
                    memcpy(this, &other, sizeof(Value));
                    other.Flags = 0;
                }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                union BonusU
                {
                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_AS3_All;
extern unsigned int S9_AS3_All;
// an AS3 error class TypeInfo the symbol map leaves unnamed
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;
void __cdecl atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            SF_INLINE void ValueStack::PopBack()
            {
                pCurrent->~Value();
                --pCurrent;
            }

            SF_INLINE bool VM::CheckObject(const Value& v)
            {
                if (v.IsNullOrUndefined())
                {
                    ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return false;
                }
                return true;
            }

            inline void VM::ThrowTypeError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_TypeErrorTI); }

            struct StackReader
            {
                StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}

                VM& GetVM() const { return VMRef; }
                bool CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                    {
                        GetVM().ThrowTypeError(VM::Error(v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
                        return false;
                    }
                    return true;
                }

                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadArgs : public StackReader
            {
                enum { eFixedArrSize = 8 };

                ReadArgs(VM& vm, UInt32 arg_count);
                ~ReadArgs();

                const Value* GetCallArgs() const { return ArgNum > eFixedArrSize ? CallArgs.Data.Data : FixedArr; }

                UInt32 ArgNum;
                Value FixedArr[eFixedArrSize];
                ArrayDH<Value, 2, ArrayDefaultPolicy> CallArgs;
            };

            struct ReadArgsObject : public ReadArgs
            {
                ReadArgsObject(VM& vm, UInt32 arg_count) : ReadArgs(vm, arg_count), ArgObject(OpStack, Value::PopPick)
                {
                    CheckObject(ArgObject);
                }

                Value ArgObject;
            };

            struct ReadArgsObjectValue : public ReadArgsObject
            {
                ReadArgsObjectValue(VM& vm, UInt32 arg_count) : ReadArgsObject(vm, arg_count), ArgValue(OpStack, Value::PopPick) {}

                Value ArgValue;
            };

            SF_INLINE void VM::ExecuteUnsafe(const Value& func, const Value& _this, unsigned argc, const Value* argv)
            {
                Value result(Value::GetUndefined());
                ExecuteInternalUnsafe(func, _this, result, argc, argv, true);
            }

            // src: PC_PDB_2019 0x1420de180
            void VM::exec_callmethod(unsigned long method_index, unsigned long arg_count)
            {
                ReadArgsObject args(*this, arg_count);
                if (IsException())
                    return;
                const Traits& tr = GetValueTraits(args.ArgObject);
                ExecuteVTableIndUnsafe(method_index, tr, args.ArgObject, arg_count, args.GetCallArgs());
            }

            inline const Value& Value::GetUndefined()
            {
                if (!(S9_AS3_All & 1))
                {
                    S9_AS3_All |= 1;
                    ::new (&v_AS3_All) Value();
                    atexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v);
                }
                return v_AS3_All;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            // stand-in: only the Number class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1f8];
                ClassTraits::Traits* TraitsNumber;
            };

            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_esc_xattr = 0x72
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
                    void exec_1OpNumber();

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };


            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_callmethod
#pragma pop_macro("SF_INLINE")

// @f4 0x1420de360  Scaleform/gfx/as3/as3_vm.cpp:3034
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_GFx_AS3_VM_exec_callobject {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            struct TypeInfo;
        }
    }
}

// an AS3 error class TypeInfo the symbol map leaves unnamed
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;

// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        T& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> Data;
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (Scaleform_String_InitStruct_vftable) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = Scaleform_String_InitStruct_vftable; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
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
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct ThunkInfo;
            struct TypeInfo;
            class Value;
            class VMFile;

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    bool IsLate() const { return ((Kind >> 2) & 1) != 0; }
                    bool IsRunTime() const { return (Kind & 3) == 1 && !IsLate(); }

                    int NamespaceIndex;
                    int NamespaceSetIndex;
                    int NameIndex;
                    unsigned Kind;
                };
            }

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }

                Value* pCurrent;
            };

            class XMLSupport
            {
            public:
                bool IsEnabled() const { return Enabled; }

                char unk00[0x28];
                bool Enabled;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eNotImplementedError = 1001,
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
                void exec_callobject(unsigned long arg_count);
                bool IsException() const { return HandleException; }
                bool CheckObject(const Value& v);
                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_TypeErrorTI); }

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* XMLSupport_;
                ValueStack OpStack;
                void* unk48[12];
                bool HandleException;
            };

            class Object;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kString = 10,
                    kObject = 12,
                    kThunkFunction = 15
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}

                static const Value& GetUndefined();
                void Assign(const ASString& v);
                void Assign(const Value& other);
                void SetNull();
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void AddRefWeakRef() const;
                void AddRefInternal() const;

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VPtr == NULL; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObject() const { return (Object*)value.VPtr; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                } value;
            };

            // stand-in: only the Call slot is reached here
            class Object
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* argv);
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_AS3_All;
extern unsigned int S9_AS3_All;
void __cdecl atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(S9_AS3_All & 1))
                {
                    S9_AS3_All |= 1;
                    ::new (&v_AS3_All) Value();
                    atexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v);
                }
                return v_AS3_All;
            }

            SF_INLINE bool VM::CheckObject(const Value& v)
            {
                if (v.IsNullOrUndefined())
                {
                    ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return false;
                }
                return true;
            }

            template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
            struct ArrayDH
            {
                T* Data;
                UPInt Size;
                SizePolicy Policy;
                MemoryHeap* pHeap;
            };

            struct StackReader
            {
                StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}

                VM& GetVM() const { return VMRef; }
                bool CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                    {
                        GetVM().ThrowTypeError(VM::Error(v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
                        return false;
                    }
                    return true;
                }

                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadArgs : public StackReader
            {
                enum { eFixedArrSize = 8 };

                ReadArgs(VM& vm, UInt32 arg_count);
                ~ReadArgs();

                const Value* GetCallArgs() const { return ArgNum > eFixedArrSize ? CallArgs.Data : FixedArr; }

                UInt32 ArgNum;
                Value FixedArr[eFixedArrSize];
                ArrayDH<Value> CallArgs;
            };

            struct ReadArgsObject : public ReadArgs
            {
                ReadArgsObject(VM& vm, UInt32 arg_count) : ReadArgs(vm, arg_count), ArgObject(OpStack.Top0())
                {
                    CheckObject(ArgObject);
                }

                Value& ArgObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            // src: PC_PDB_2019 0x1420de360
            void VM::exec_callobject(unsigned long arg_count)
            {
                ReadArgsObject args(*this, arg_count);
                if (IsException())
                    return;
                args.ArgObject.GetObject()->Call(Value::GetUndefined(), args.ArgObject, arg_count, args.GetCallArgs());
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_callobject
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e1110  Scaleform/gfx/as3/as3_vm.cpp:3107
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_GFx_AS3_VM_exec_construct {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            struct TypeInfo;
        }
    }
}

// an AS3 error class TypeInfo the symbol map leaves unnamed
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;

// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        T& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> Data;
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (Scaleform_String_InitStruct_vftable) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = Scaleform_String_InitStruct_vftable; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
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
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct ThunkInfo;
            struct TypeInfo;
            class Value;
            class VMFile;

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    bool IsLate() const { return ((Kind >> 2) & 1) != 0; }
                    bool IsRunTime() const { return (Kind & 3) == 1 && !IsLate(); }

                    int NamespaceIndex;
                    int NamespaceSetIndex;
                    int NameIndex;
                    unsigned Kind;
                };
            }

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }

                Value* pCurrent;
            };

            class XMLSupport
            {
            public:
                bool IsEnabled() const { return Enabled; }

                char unk00[0x28];
                bool Enabled;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eNotImplementedError = 1001,
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    eCannotCallMethodAsConstructor = 1064,
                    eNotConstructorError = 1115,
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
                void exec_construct(unsigned long arg_count);
                bool IsException() const { return HandleException; }
                bool CheckObject(const Value& v);
                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_TypeErrorTI); }

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* XMLSupport_;
                ValueStack OpStack;
                void* unk48[12];
                bool HandleException;
            };

            class Object;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kVTableInd = 7,
                    kString = 10,
                    kObject = 12,
                    kThunkFunction = 15,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}

                static const Value& GetUndefined();
                void Assign(const ASString& v);
                void Assign(const Value& other);
                void SetNull();
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void AddRefWeakRef() const;
                void AddRefInternal() const;

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VPtr == NULL; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObject() const { return (Object*)value.VPtr; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                } value;
            };

            // stand-in: only the Call slot is reached here
            class Object
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* argv);
                virtual void vf50();
                virtual void vf58();
                virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall = false);
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_AS3_All;
extern unsigned int S9_AS3_All;
void __cdecl atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(S9_AS3_All & 1))
                {
                    S9_AS3_All |= 1;
                    ::new (&v_AS3_All) Value();
                    atexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v);
                }
                return v_AS3_All;
            }

            SF_INLINE bool VM::CheckObject(const Value& v)
            {
                if (v.IsNullOrUndefined())
                {
                    ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return false;
                }
                return true;
            }

            template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
            struct ArrayDH
            {
                T* Data;
                UPInt Size;
                SizePolicy Policy;
                MemoryHeap* pHeap;
            };

            struct StackReader
            {
                StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}

                VM& GetVM() const { return VMRef; }
                bool CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                    {
                        GetVM().ThrowTypeError(VM::Error(v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
                        return false;
                    }
                    return true;
                }

                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadArgs : public StackReader
            {
                enum { eFixedArrSize = 8 };

                ReadArgs(VM& vm, UInt32 arg_count);
                ~ReadArgs();

                const Value* GetCallArgs() const { return ArgNum > eFixedArrSize ? CallArgs.Data : FixedArr; }

                UInt32 ArgNum;
                Value FixedArr[eFixedArrSize];
                ArrayDH<Value> CallArgs;
            };

            struct ReadArgsObject : public ReadArgs
            {
                ReadArgsObject(VM& vm, UInt32 arg_count) : ReadArgs(vm, arg_count), ArgObject(OpStack.Top0())
                {
                    CheckObject(ArgObject);
                }

                Value& ArgObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            // src: PC_PDB_2019 0x1420e1110
            void VM::exec_construct(unsigned long arg_count)
            {
                ReadArgsObject args(*this, arg_count);
                if (IsException())
                    return;
                Value& _this = args.ArgObject;
                if (_this.IsNullOrUndefined())
                    ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, *this));
                else if (_this.GetKind() == Value::kVTableInd || _this.GetKind() == Value::kVTableIndClosure)
                    ThrowTypeError(VM::Error(VM::eCannotCallMethodAsConstructor, *this));
                else if (!_this.IsObject())
                    ThrowTypeError(VM::Error(VM::eNotConstructorError, *this));
                else
                    _this.GetObject()->Construct(_this, arg_count, args.GetCallArgs(), false);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_construct
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e12c0  Scaleform/gfx/as3/as3_vm.cpp:3182
namespace ns_Scaleform_GFx_AS3_VM_exec_constructprop {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp, VM::exec_constructprop
// src: PC_PDB_2019 0x1420e12c0

namespace Scaleform {

typedef unsigned long UInt32;
typedef size_t UPInt;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void Free(void* p);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" int atexit(void (*)());

namespace Scaleform { namespace GFx { namespace AS3 { struct TypeInfo; } } }
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_ReferenceErrorTI;

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    UInt32 RefCount;
    UInt32 HashFlags;
    unsigned Size;

    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
    ASStringNode* pNode;
};

namespace AS3 {

class VM;
class VMFile;
class VMAppDomain;
class Value;
class Traits;
class Class;
class ThunkInfo;
class VTable;
class SlotInfo;
class PropRef;
class Object;

namespace Abc
{
    class Multiname
    {
        long Ind;
        long NextIndex;
        long NameIndex;
        long Kind;
    };
    enum MultinameKindBits { MN_NS_Qualified = 0, MN_NS_Runtime = 1, MN_NS_Multi = 2, MN_NS_Mask = 3 };
}

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
    bool Result;
};

class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();
    void AddRef() const
    {
        ++RefCount;
        RefCount = (RefCount & ~(7u << 28)) | 0;
        RefCount &= ~0x400000u;
    }
    void* pRCC;
    void* pPrev;
    void* pNext;
    mutable UInt32 RefCount;
};

class Object : public RefCountBaseGC
{
public:
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall = false);
};

class WeakProxy
{
public:
    void Release()
    {
        if (--RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }
    int RefCount;
};

class Value
{
public:
    enum KindType
    {
        kUndefined = 0, kBoolean, kInt, kUInt, kNumber,
        kThunk, kMethodInd, kVTableInd,
        kInstanceTraits, kClassTraits,
        kString, kNamespace,
        kObject, kClass, kFunction, kThunkFunction, kThunkClosure, kVTableIndClosure
    };
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    struct V1U
    {
        union
        {
            bool VBool;
            int VInt;
            ASStringNode* VStr;
            Object* VObj;
        };
    };
    struct VS_
    {
        V1U _1;
        Object* _2;
    };
    union VU
    {
        VU() {}
        VU(Object* v) { VS._1.VObj = v; }
        VS_ VS;
    };

    Value() : Flags(kUndefined) {}
    ~Value() { Release(); }

    static const Value& GetUndefined()
    {
        static Value v;
        return v;
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    Object* GetObject() const { return value.VS._1.VObj; }

    void AssignUnsafe(const Value& other);
    void AssignUnsafe(Object* v);

    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const
    {
        if (value.VS._1.VObj)
            value.VS._1.VObj->AddRef();
    }
    void AddRefClosure() const
    {
        if (value.VS._2)
            value.VS._2->AddRef();
    }
    void AddRefWeakRef() const { ++Bonus.pWeakProxy->RefCount; }
    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            AddRefString();
            break;
        case kNamespace: case kObject: case kClass: case kFunction: case kThunkFunction:
            AddRefObject();
            break;
        case kThunkClosure: case kVTableIndClosure:
            AddRefClosure();
            break;
        default:
            break;
        }
    }
    void ReleaseInternal();
    void ReleaseWeakRef()
    {
        Bonus.pWeakProxy->Release();
        Bonus.pWeakProxy = 0;
        value.VS._1.VObj = 0;
        value.VS._2 = 0;
        Flags = (Flags & ~kindMask) | kUndefined;
        Flags &= ~weakRefMask;
    }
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

    UInt32 Flags;
    Extra Bonus;
    VU value;
};

inline void Value::AssignUnsafe(const Value& other)
{
    if (&other != this)
    {
        _mm_prefetch((const char*)&other, _MM_HINT_T1);
        memcpy(this, &other, sizeof(Value));
        AddRef();
    }
}

inline void Value::AssignUnsafe(Object* v)
{
    Release();
    Flags = (Flags & ~kindMask) | kObject;
    value = v;
    AddRefObject();
}

class ValueArrayDH
{
public:
    const Value* GetDataPtr() const { return Data; }
    const Value* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ValueStack
{
public:
    Value& Top0() const { return *pCurrent; }
    void Release0() { --pCurrent; }
    Value* pCurrent;
};

class Multiname;

class StackReader
{
public:
    StackReader(VM& vm);
    VM& VMRef;
    ValueStack& OpStack;

    void CheckObject(const Value& v) const;
    VM& GetVM() const { return VMRef; }
    ValueStack& GetOpStack() { return OpStack; }
    Value& Back() { return GetOpStack().Top0(); }
protected:
    void Read(Multiname& obj);
};

class Multiname
{
public:
    Multiname(VMFile& file, const Abc::Multiname& mn);
    ~Multiname();
    bool IsQName() const
    {
        const int bits = Kind & Abc::MN_NS_Mask;
        return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
    }
    int Kind;
    RefCountBaseGC* Obj;
    Value Name;
};

struct ReadArgs : public StackReader
{
    ReadArgs(VM& vm, UInt32 arg_count);
    ~ReadArgs();
    const Value* GetCallArgs() const
    {
        if (ArgNum <= 8)
            return FixedArr;
        else
            return CallArgs.GetDataPtr();
    }
    const unsigned ArgNum;
    Value FixedArr[8];
    ValueArrayDH CallArgs;
};

struct ReadArgsMn : public ReadArgs
{
    inline ReadArgsMn(VMFile& file, UInt32 arg_count, const Abc::Multiname& mn);
    Multiname ArgMN;
};

struct ReadArgsMnObjectRef : public ReadArgsMn
{
    inline ReadArgsMnObjectRef(VMFile& file, UInt32 arg_count, const Abc::Multiname& mn);
    Value& ArgObject;
};

struct TypeInfo;
enum FindPropAttr { FindGet, FindSet, FindCall };
void FindObjProperty(PropRef& result, VM& vm, const Value& scope, const Multiname& mn, FindPropAttr attr = FindGet);

class SlotInfo
{
public:
    enum ValTarget { valGet, valExecute };
    CheckResult GetSlotValueUnsafe(VM& vm, Value& value, const Value& _this, const VTable* vt = 0, ValTarget vtt = valGet) const;
};

class PropRef
{
public:
    PropRef() : pSI(0), SlotIndex(0) {}
    operator bool() const { return IsFound(); }
    bool IsFound() const
    {
        return !(This.IsUndefined() || (IsAsValue() && GetAsValue() == 0) || (IsAsObject() && GetAsObject() == 0));
    }
    enum { SlotInfoFlagMask = 0, ValueFlagMask = 1U, ObjectFlagMask = 2U };
    bool IsAsValue() const { return ((UPInt)pValue & ValueFlagMask) != 0; }
    bool IsAsObject() const { return ((UPInt)pValue & ObjectFlagMask) != 0; }
    Value* GetAsValue() const { return reinterpret_cast<Value*>((UPInt)pValue & ~ValueFlagMask); }
    Object* GetAsObject() const { return reinterpret_cast<Object*>((UPInt)pValue & ~ObjectFlagMask); }
    CheckResult GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt = SlotInfo::valGet) const
    {
        bool result = true;
        switch ((UPInt)pValue & 3U)
        {
        case 0:
            result = pSI->GetSlotValueUnsafe(vm, value, This, 0, vtt);
            break;
        case 1:
            value.AssignUnsafe(*GetAsValue());
            break;
        case 2:
            value.AssignUnsafe(GetAsObject());
            break;
        default:
            break;
        }
        return result;
    }
    union
    {
        const SlotInfo* pSI;
        Value* pValue;
        Object* pObject;
    };
    UPInt SlotIndex;
    Value This;
};

class InstanceTraits_Traits;
class Class
{
public:
    virtual ~Class();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void Construct(Value& _this, unsigned argc, const Value* argv, bool extCall = false);
};

namespace InstanceTraits
{
    class Traits
    {
    public:
        virtual ~Traits();
        virtual void vf1();
        virtual void vf2();
        virtual void vf3();
        virtual void vf4();
        virtual void vf5();
        virtual void vf6();
        virtual void vf7();
        virtual void vf8();
        virtual void vf9();
        virtual void InitOnDemand() const;
        Class& GetClass()
        {
            if (!pConstructor)
                InitOnDemand();
            return *pConstructor;
        }
        unsigned char pad8[0x80];
        Class* pConstructor;
    };
}

namespace ClassTraits
{
    class Traits
    {
    public:
        InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
        unsigned char pad[0xc8];
        InstanceTraits::Traits* ITraits;
    };
}

class VM
{
public:
    enum ErrorID
    {
        eConvertNullToObjectError = 0x3f1,
        eConvertUndefinedToObjectError = 0x3f2,
        eCannotCallMethodAsConstructor = 0x428,
        eUndefinedVarError = 0x429,
        ePropertyNotFoundError = 0x42d
    };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };

    virtual ~VM();
    bool IsException() const { return HandleException; }
    const ClassTraits::Traits* Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain);
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
    void ThrowTypeError(const Error& e);
    void ThrowReferenceError(const Error& e);
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);
    void Execute(const Value& func, const Value& _this, unsigned argc, const Value* argv, bool discard_result = false)
    {
        Value result = Value::GetUndefined();
        ExecuteInternalUnsafe(func, _this, result, argc, argv, !discard_result);
    }
    void exec_constructprop(VMFile& file, const Abc::Multiname& mn, unsigned long arg_count);

    unsigned char pad8[0xa0];
    bool HandleException;
};

class VMAppDomain;

class VMFile
{
public:
    VM& GetVM() const { return VMRef; }
    VMAppDomain& GetAppDomain() const { return *AppDomain; }
    unsigned char pad[0x28];
    VM& VMRef;
    VMAppDomain* AppDomain;
};

inline ReadArgsMn::ReadArgsMn(VMFile& file, UInt32 arg_count, const Abc::Multiname& mn)
    : ReadArgs(file.GetVM(), arg_count)
    , ArgMN(file, mn)
{
    Read(ArgMN);
}

inline ReadArgsMnObjectRef::ReadArgsMnObjectRef(VMFile& file, UInt32 arg_count, const Abc::Multiname& mn)
    : ReadArgsMn(file, arg_count, mn)
    , ArgObject(Back())
{
    CheckObject(ArgObject);
}

inline void StackReader::CheckObject(const Value& v) const
{
    if (v.IsNullOrUndefined())
        GetVM().ThrowTypeError(VM::Error(
            v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError,
            GetVM()));
}

inline void VM::ThrowTypeError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_TypeErrorTI); }
inline void VM::ThrowReferenceError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_ReferenceErrorTI); }

} } }

namespace Scaleform { namespace GFx { namespace AS3 {

void VM::exec_constructprop(VMFile& file, const Abc::Multiname& mn, unsigned long arg_count)
{
    ReadArgsMnObjectRef args(file, arg_count, mn);

    if (IsException())
        return;

    if (args.ArgMN.IsQName())
    {
        const ClassTraits::Traits* ctr = Resolve2ClassTraits(args.ArgMN, file.GetAppDomain());

        if (ctr)
        {
            InstanceTraits::Traits& itr = ctr->GetInstanceTraits();

            itr.GetClass().Construct(args.ArgObject, arg_count, args.GetCallArgs());
            return;
        }
    }

    PropRef prop;

    FindObjProperty(prop, *this, args.ArgObject, args.ArgMN);

    if (prop)
    {
        Value value;

        if (!prop.GetSlotValueUnsafe(*this, value))
            return;

        if (value.IsNullOrUndefined())
            return ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, *this));

        const Value::KindType kind = value.GetKind();
        if (kind == Value::kVTableInd || kind == Value::kVTableIndClosure)
            return ThrowTypeError(VM::Error(VM::eCannotCallMethodAsConstructor, *this));

        if (!Value::IsObject(kind))
            return ThrowReferenceError(VM::Error(VM::eUndefinedVarError, *this));

        value.GetObject()->Construct(args.ArgObject, arg_count, args.GetCallArgs());
    }
    else
    {
        return ThrowReferenceError(VM::Error(VM::ePropertyNotFoundError, *this));
    }
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_constructprop

// @f4 0x1420e1800  Scaleform/gfx/as3/as3_tracer.cpp:266
namespace ns_Scaleform_GFx_AS3_TR_State_exec_constructsuper {
namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (class name).  Free is vtable slot 12.
class MemoryHeap {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void Free(void* p);  // 60
};

}  // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap

namespace Scaleform {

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
        T* pdata = p;
        for (UPInt i = 0; i < count; ++i, ++pdata)
            ::new (pdata) T();
    }
};

// src: Scaleform SDK (class shape): the dynamic-heap array keeps its heap address.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;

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

template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;

    ValueType Pop();

    ArrayData Data;
};

namespace GFx {
namespace AS3 {

    struct WeakProxy {
        int RefCount;
    };

    class Value {
    public:
        enum KindType { kThunkClosure = 9 };
        enum { kKindMask = 0x1f, kWeakRefBit = 9 };

        __forceinline ~Value() { Release(); }

        KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
        bool IsRefCounted() const { return GetKind() > kThunkClosure; }
        bool IsWeakRef() const { return ((Flags >> kWeakRefBit) & 1) != 0; }

        __forceinline void Release()
        {
            const unsigned int flags = Flags;
            if (IsRefCounted()) {
                if (IsWeakRef()) {
                    WeakProxy* pProxy = Bonus.pWeakProxy;
                    if (--pProxy->RefCount == 0)
                        Scaleform_Memory_pGlobalHeap->Free(pProxy);
                    Flags = flags & ~(kKindMask | (1u << kWeakRefBit));
                    Bonus.pWeakProxy = nullptr;
                    p0 = nullptr;
                    p1 = nullptr;
                } else {
                    ReleaseInternal();
                }
            }
        }

        void ReleaseInternal();  // Value::ReleaseInternal

        // src: Scaleform SDK (shape): drop the proxy reference, then the value is undefined.
        void ReleaseWeakRef()
        {
            if (--Bonus.pWeakProxy->RefCount == 0)
                Scaleform_Memory_pGlobalHeap->Free(Bonus.pWeakProxy);
            Flags &= ~(kKindMask | (1u << kWeakRefBit));
            Bonus.pWeakProxy = nullptr;
            p0 = nullptr;
            p1 = nullptr;
        }

        unsigned int Flags;  // 00
        union {
            WeakProxy* pWeakProxy;
        } Bonus;             // 08
        void* p0;            // 10
        void* p1;            // 18
    };

    namespace Instances {
        namespace fl {
            class Namespace;
        }
    }


    // src: PC_PDB_2019 (class and member names)
    class VM;

    class VMFile {
    public:
        char pad00[0x28];
        VM* pVM;  // 28
    };

    class CallFrame {
    public:
        char pad00[0x28];
        VMFile* pFile;  // 28
    };

    namespace Abc {
        namespace Code {
            enum OpCode { op_constructsuper = 0x49 };
        }
    }

    namespace TR {
        class State;
    }

    // src: PC_PDB_2019 (class and member names)
    class Tracer {
    private:
        friend class TR::State;
        void PushNewOpCode(Abc::Code::OpCode op, UPInt arg);

        VM& GetVM() const { return *pCallFrame->pFile->pVM; }

        char pad00[0x20];
        CallFrame* pCallFrame;  // 20
    };

    namespace TR {

        // src: PC_PDB_2019 (class and member names).  Reasoned layout.
        class State {
        public:
            void exec_constructsuper(unsigned long arg_count);

            Value PopOpValue() { return reinterpret_cast<ArrayBase<ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> >&>(OpStack).Pop(); }

            Value& GetRegister(unsigned long ind) { return Registers[ind]; }

            void PushOp(const Value& v) { OpStack.PushBack(v); }

            Tracer* pTracer;                 // 00
            char pad08[0x18 - 0x08];
            Value* Registers;                // 18
            char pad20[0x38 - 0x20];
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> OpStack;     // 38
            ArrayDataDH<Value, AllocatorDH<Value, 2>, ArrayDefaultPolicy> ScopeStack;  // 58
        };

        // src: PC_PDB_2019 (struct names).  The arguments an instruction reads off the stack.
        struct ReadArgs {
            ReadArgs(VM& vm, State& s, unsigned long arg_count);
            ~ReadArgs();

            VM& rVM;          // 00
            State& rState;    // 08
            unsigned ArgNum;  // 10
            char pad14[0x140 - 0x14];
        };

        struct ReadArgsObject : public ReadArgs {
            ReadArgsObject(VM& vm, State& s, unsigned long arg_count) : ReadArgs(vm, s, arg_count), ArgObject(s.PopOpValue()) { ++ArgNum; }

            Value ArgObject;  // 140
        };

    }  // namespace TR
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1420e1800
void TR::State::exec_constructsuper(unsigned long arg_count)
{
    pTracer->PushNewOpCode(Abc::Code::op_constructsuper, arg_count);
    ReadArgsObject args(pTracer->GetVM(), *this, arg_count);
}
}   // namespace ns_Scaleform_GFx_AS3_TR_State_exec_constructsuper

// @f4 0x1420e1900  Scaleform/gfx/as3/as3_vm.cpp:3145
#pragma push_macro("SF_INLINE")
namespace ns_Scaleform_GFx_AS3_VM_exec_constructsuper {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long SInt32;
    typedef unsigned long UInt32;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (Scaleform_String_InitStruct_vftable) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = Scaleform_String_InitStruct_vftable; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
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
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace InstanceTraits
            {
                class Traits;
            }

            struct ThunkInfo;
            class Value;

            // stand-in: only the parent link and the Super slot are reached here
            class Traits
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual void vf40();
                virtual void vf48();
                virtual void vf50();
                virtual void vf58();
                virtual void Super(const Traits& ot, Value& _this, unsigned argc, const Value* argv) const;

                const Traits* GetParent() const { return pParent; }

                char unk08[0x88];
                const Traits* pParent;
            };
            struct TypeInfo;
            class Value;

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }
                void PopBack();

                Value* pCurrent;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                void exec_constructsuper(const Traits& ot, unsigned long arg_count);
                Traits& GetValueTraits(const Value& v) const;
                bool IsException() const { return HandleException; }
                void ExecuteUnsafe(const Value& func, const Value& _this, unsigned argc, const Value* argv);

            private:
                void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack);
                void ExecuteVTableIndUnsafe(UInt32 ind, const Traits& tr, Value& _this, unsigned argc, const Value* argv);

            public:
                bool CheckObject(const Value& v);
                void ThrowTypeError(const Error& e);

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                InstanceTraits::Traits& GetITraitsNumber() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[5];
                ValueStack OpStack;
                void* unk48[8];
                ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
                bool HandleException;
            };

            class Object;
            class Value;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                        other.AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                        Release();
                }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            Scaleform_Memory_pGlobalHeap->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.VS.VObj1 = 0;
                        value.VS.VObj2 = 0;
                    }
                    else
                        ReleaseInternal();
                }

                Value() : Flags(kUndefined) { Bonus.pWeakProxy = 0; }
                enum PopPickType { PopPick };
                SF_INLINE Value(ValueStack& s, PopPickType) : Flags(s.Top0().Flags), Bonus(s.Top0().Bonus), value(s.Top0().value) { --s.pCurrent; }
                Value(InstanceTraits::Traits& tr) { Bonus.pWeakProxy = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                static const Value& GetUndefined();
                void AssignUnsafe(const Value& other);
                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++(Bonus.pWeakProxy)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = Bonus.pWeakProxy;
                    if (--p->RefCount == 0)
                        Scaleform_Memory_pGlobalHeap->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS.VObj1 == NULL; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                void PickUnsafe(Value& other)
                {
                    _mm_prefetch((const char*)&other, _MM_HINT_T1);
                    memcpy(this, &other, sizeof(Value));
                    other.Flags = 0;
                }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                union BonusU
                {
                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value v_AS3_All;
extern unsigned int S9_AS3_All;
// an AS3 error class TypeInfo the symbol map leaves unnamed
extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_TypeErrorTI;
void __cdecl atexit_Scaleform_GFx_AS3_Value_GetUndefined_v();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            SF_INLINE void ValueStack::PopBack()
            {
                pCurrent->~Value();
                --pCurrent;
            }

            SF_INLINE bool VM::CheckObject(const Value& v)
            {
                if (v.IsNullOrUndefined())
                {
                    ThrowTypeError(Error(v.IsNull() ? eConvertNullToObjectError : eConvertUndefinedToObjectError, *this));
                    return false;
                }
                return true;
            }

            inline void VM::ThrowTypeError(const Error& e) { ThrowErrorInternal(e, Scaleform_GFx_AS3_fl_TypeErrorTI); }

            struct StackReader
            {
                StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}

                VM& GetVM() const { return VMRef; }
                bool CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                    {
                        GetVM().ThrowTypeError(VM::Error(v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
                        return false;
                    }
                    return true;
                }

                VM& VMRef;
                ValueStack& OpStack;
            };

            struct ReadArgs : public StackReader
            {
                enum { eFixedArrSize = 8 };

                ReadArgs(VM& vm, UInt32 arg_count);
                ~ReadArgs();

                const Value* GetCallArgs() const { return ArgNum > eFixedArrSize ? CallArgs.Data.Data : FixedArr; }

                UInt32 ArgNum;
                Value FixedArr[eFixedArrSize];
                ArrayDH<Value, 2, ArrayDefaultPolicy> CallArgs;
            };

            struct ReadArgsObject : public ReadArgs
            {
                ReadArgsObject(VM& vm, UInt32 arg_count) : ReadArgs(vm, arg_count), ArgObject(OpStack, Value::PopPick)
                {
                    CheckObject(ArgObject);
                }

                Value ArgObject;
            };

            struct ReadArgsObjectValue : public ReadArgsObject
            {
                ReadArgsObjectValue(VM& vm, UInt32 arg_count) : ReadArgsObject(vm, arg_count), ArgValue(OpStack, Value::PopPick) {}

                Value ArgValue;
            };

            SF_INLINE void VM::ExecuteUnsafe(const Value& func, const Value& _this, unsigned argc, const Value* argv)
            {
                Value result(Value::GetUndefined());
                ExecuteInternalUnsafe(func, _this, result, argc, argv, true);
            }

            // src: PC_PDB_2019 0x1420e1900
            void VM::exec_constructsuper(const Traits& ot, unsigned long arg_count)
            {
                ReadArgsObject args(*this, arg_count);
                if (IsException())
                    return;
                const Traits* parent = ot.GetParent();
                if (parent)
                    parent->Super(ot, args.ArgObject, arg_count, args.GetCallArgs());
            }

            inline const Value& Value::GetUndefined()
            {
                if (!(S9_AS3_All & 1))
                {
                    S9_AS3_All |= 1;
                    ::new (&v_AS3_All) Value();
                    atexit(atexit_Scaleform_GFx_AS3_Value_GetUndefined_v);
                }
                return v_AS3_All;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            // stand-in: only the Number class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1f8];
                ClassTraits::Traits* TraitsNumber;
            };

            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_esc_xattr = 0x72
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
                    void exec_1OpNumber();

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                    Tracer* pTracer;
                    void* unk08[6];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };


            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VM_exec_constructsuper
#pragma pop_macro("SF_INLINE")

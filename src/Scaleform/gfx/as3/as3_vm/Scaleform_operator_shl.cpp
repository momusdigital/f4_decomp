#include "f4_common.h"
#include <intrin.h>

// src: PC_PDB_2019 0x142072370 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, member, method, enumeration, enumerator and parameter names, layouts, base
// classes, template arguments, the formatter's local parsed_format)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, SysAllocPaged*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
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

    // src: PDB 1.10.155 (struct, T, ExchangeAdd_NoSync)
    struct AtomicOpsRaw_4ByteImpl
    {
        typedef long T;

        static T ExchangeAdd_NoSync(volatile T* target, T amount) { return _InterlockedExchangeAdd(target, amount); }
    };

    // src: PDB 1.10.155 (class, C2T_union with its members, ExchangeAdd_NoSync): the value passes through a union of
    // the class and the raw type
    template <class Counted>
    class AtomicOps
    {
        union C2T_union
        {
            Counted c;
            AtomicOpsRaw_4ByteImpl::T t;
        };

    public:
        static Counted ExchangeAdd_NoSync(volatile Counted* target, Counted amount)
        {
            C2T_union u;
            u.c = amount;
            u.t = AtomicOpsRaw_4ByteImpl::ExchangeAdd_NoSync(target, u.t);
            return u.c;
        }
    };

    class StringBuffer;

    // src: PDB 1.10.155 (members with their union, DataDesc with its members, Release, GetLengthFlagBit and GetSize,
    // HeapType with its enumerators, InitStruct with its slots, the constructor, the destructor, GetData, ToCStr,
    // GetSize): a counted UTF-8 string; the low bits of the data pointer hold the heap type
    class String
    {
    public:
        struct DataDesc
        {
            // the last user frees the data
            void Release()
            {
                if ((AtomicOps<long>::ExchangeAdd_NoSync(&RefCount, -1) - 1) == 0)
                {
                    Memory::Free(this);
                }
            }

            // the top bit of Size says whether the length equals the size
            static unsigned __int64 GetLengthFlagBit() { return static_cast<unsigned __int64>(1) << 63; }
            unsigned __int64 GetSize() const { return Size & ~GetLengthFlagBit(); }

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

        struct InitStruct
        {
            virtual ~InitStruct();
            virtual void InitString(char*, unsigned __int64) const = 0;
        };

        String();
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(HT_Mask)); }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }

    private:
        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (AppendString)
    class StringBuffer
    {
    public:
        void AppendString(const char*, __int64 = -1);
    };

    // src: PDB 1.10.155 (base, members, Sink with its DataType, StrDataType, SinkDataType and constructor, the
    // constructor, the destructor, Parse, FormatD1, FinishFormatD, GetStrSize): a formatter writing to a sink
    class MsgFormat : private String::InitStruct
    {
    public:
        class Sink
        {
        public:
            Sink(String& text) : Type(tStr), SinkData(text) {}

        private:
            enum DataType
            {
                tStr,
                tStrBuffer,
                tDataPtr
            };

            struct StrDataType
            {
                const char* pStr;
                unsigned __int64 Size;
            };

            union SinkDataType
            {
                SinkDataType(String& text) : pStr(&text) {}

                String* pStr;
                StringBuffer* pStrBuffer;
                StrDataType DataPtr;
            };

            DataType Type;
            SinkDataType SinkData;
        };

        MsgFormat(const Sink&);
        virtual ~MsgFormat();

        void Parse(const char*);
        template <typename T> void FormatD1(const T&);
        void FinishFormatD();
        unsigned __int64 GetStrSize() const { return StrSize; }

    private:
        void InitString(char*, unsigned __int64) const;

        uint8_t unknown008[0x8];
        unsigned __int64 StrSize;
        uint8_t unknown018[0x3e0];
    };

    // src: PDB 1.10.155 (function name, parameters, the local parsed_format)
    template <typename Argument>
    inline unsigned __int64 Format(const MsgFormat::Sink& result, const char* fmt, const Argument& v1)
    {
        MsgFormat parsed_format(result);
        parsed_format.Parse(fmt);
        parsed_format.FormatD1(v1);
        parsed_format.FinishFormatD();
        return parsed_format.GetStrSize();
    }

    // src: PDB 1.10.155 (function name, parameter)
    template <typename T>
    String AsString(const T& v)
    {
        String text;
        Format(text, "{0}", v);
        return text;
    }

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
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
            uint8_t unknown010[0x8];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member, ToCStr, GetSize)
        class ASConstString
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            unsigned __int64 GetSize() const { return pNode->Size; }

        protected:
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, the constructor from a node, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                node->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (class, members, the kinds and the kind mask, Extra with its member, V1U with the members
            // used here, V2U, VStruct and VU with their members, GetKind, AsBool, AsInt, AsUInt, AsNumber, AsString): an
            // ActionScript value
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
                    kString = 10
                };

                enum
                {
                    kindMask = 0x1F
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    long VInt;
                    unsigned long VUInt;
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
                    double VNumber;
                    VStruct VS;
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }

                bool AsBool() const { return value.VS._1.VBool; }
                long AsInt() const { return value.VS._1.VInt; }
                unsigned long AsUInt() const { return value.VS._1.VUInt; }
                double AsNumber() const { return value.VNumber; }
                ASString AsString() const { return ASString(value.VS._1.VStr); }

            private:
                unsigned long Flags;
                Extra Bonus;
                VU value;
            };
        }
    }

    inline StringBuffer& operator<<(StringBuffer& buffer, const char* text)
    {
        buffer.AppendString(text);
        return buffer;
    }

    inline StringBuffer& operator<<(StringBuffer& buffer, const String& text)
    {
        buffer.AppendString(text.ToCStr(), text.GetSize());
        return buffer;
    }

    inline StringBuffer& operator<<(StringBuffer& buffer, const GFx::ASString& text)
    {
        buffer.AppendString(text.ToCStr(), text.GetSize());
        return buffer;
    }

    // Appends v to sb as text: booleans as true or false, numbers formatted, strings as they are; other kinds add
    // nothing.
    StringBuffer& operator<<(StringBuffer& sb, const GFx::AS3::Value& v)
    {
        using GFx::AS3::Value;

        switch (v.GetKind())
        {
        case Value::kBoolean:
            sb << (v.AsBool() ? "true" : "false");
            break;
        case Value::kInt:
            sb << AsString(v.AsInt());
            break;
        case Value::kUInt:
            sb << AsString(v.AsUInt());
            break;
        case Value::kNumber:
            sb << AsString(v.AsNumber());
            break;
        case Value::kString:
            sb << v.AsString();
            break;
        default:
            break;
        }

        return sb;
    }
}

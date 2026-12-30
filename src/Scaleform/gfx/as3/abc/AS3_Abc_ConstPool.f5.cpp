// Functions of Scaleform/gfx/as3/abc/AS3_Abc_ConstPool in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1421b0470  Scaleform/gfx/as3/abc/AS3_Abc_ConstPool.cpp:140
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class StringDataPtr
    {
    public:
        StringDataPtr() : pStr(0), Size(0) {}
        StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}
        StringDataPtr(const char* pstr) : pStr(pstr), Size(strlen(pstr)) {}

        StringDataPtr& operator=(const StringDataPtr& other) { pStr = other.pStr; Size = other.Size; return *this; }
        bool operator==(const StringDataPtr& other) const
        {
            return other.Size == Size &&
                   (other.pStr == pStr || (pStr && other.pStr && strncmp(pStr, other.pStr, Size) == 0));
        }

        const char* pStr;
        UPInt       Size;
    };

    template <class T>
    class ArrayLH
    {
    public:
        const T& operator[](UPInt index) const { return Data[index]; }

        T*    Data;
        UPInt Size;
        UPInt Capacity;   // guessed name (array policy)
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                template <class T> int ReadU30(const T*& pData);
                template <class T> StringDataPtr ReadStringPtr(const T*& pData, UPInt size);

                class StringView
                {
                public:
                    StringDataPtr ToStringDataPtr() const
                    {
                        const unsigned char* pData = pBytes;
                        if (pData == 0)
                            return StringDataPtr("", 0);
                        const int size = ReadU30(pData);
                        return ReadStringPtr(pData, size);
                    }

                    const unsigned char* pBytes;   // guessed name
                };

                enum NamespaceKind
                {
                    kNamespacePublic = 0,   // guessed name
                    kNamespaceBit4   = 4,   // guessed name: the bit IsPublic ignores
                };

                class NamespaceInfo
                {
                public:
                    bool IsPublic() const { return (Kind & ~kNamespaceBit4) == kNamespacePublic; }

                    NamespaceKind Kind;
                    StringDataPtr Uri;   // guessed name
                };

                class NamespaceSetInfo
                {
                public:
                    const unsigned char* pUnknown00;   // meaning unknown
                };

                enum MultinameKind
                {
                    kQualifiedName        = 0,   // guessed name
                    kRuntimeQualifiedName = 1,   // guessed name
                };

                class Multiname;

                class ConstPool
                {
                public:
                    StringDataPtr GetString(UPInt index) const { return ConstStr[index].ToStringDataPtr(); }
                    const NamespaceInfo& GetNamespace(UPInt index) const
                    {
                        return index == 0 ? any_namespace : ConstNamespace[index];
                    }

                    unsigned long             DoubleCount;
                    const unsigned char*      Doubles;
                    ArrayLH<long>             ConstInt;
                    ArrayLH<unsigned long>    ConstUInt;
                    ArrayLH<StringView>       ConstStr;
                    ArrayLH<NamespaceInfo>    ConstNamespace;
                    ArrayLH<NamespaceSetInfo> const_ns_set;
                    ArrayLH<Multiname>        const_multiname;
                    const NamespaceInfo       any_namespace;
                };

                class Multiname
                {
                public:
                    bool IsNumericType(const ConstPool& cp) const;
                    bool IsPrimitiveType(const ConstPool& cp) const;

                    MultinameKind GetKind() const { return static_cast<MultinameKind>(Kind & 3); }
                    bool IsQName() const
                    {
                        const MultinameKind kind = GetKind();
                        return kind == kQualifiedName || kind == kRuntimeQualifiedName;
                    }
                    StringDataPtr GetName(const ConstPool& cp) const { return cp.GetString((unsigned long)NameIndex); }
                    const NamespaceInfo& GetNamespace(const ConstPool& cp) const { return cp.GetNamespace(Ind); }

                    long          Ind;
                    long          NextIndex;
                    long          NameIndex;
                    MultinameKind Kind;
                };

                // src: PC_PDB_2019 0x1421b0470
                bool Multiname::IsPrimitiveType(const ConstPool& cp) const
                {
                    bool result = IsNumericType(cp);
                    if (!result && IsQName())
                    {
                        StringDataPtr name;
                        name = GetName(cp);
                        const NamespaceInfo& ns = GetNamespace(cp);
                        if (ns.IsPublic() && ns.Uri.Size == 0)
                            result = name == StringDataPtr("Boolean") || name == StringDataPtr("String");
                    }
                    return result;
                }
            }
        }
    }
}

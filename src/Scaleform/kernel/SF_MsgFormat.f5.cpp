// Functions of Scaleform/kernel/SF_MsgFormat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1421b9a30  Scaleform/kernel/SF_MsgFormat.cpp:95
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MsgFormat.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421b9a30
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform { namespace Alg {
template <typename T>   inline const T PMin(const T a, const T b)
{
    typedef char assertion_failed___FILE___74[2*!!(sizeof(T) == sizeof(UPInt))-1] ;;
    return (a < b) ? a : b;
}
}}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
class StringDataPtr
{
public:
    StringDataPtr() : pStr(0), Size(0) {}
public:
    const char* ToCStr() const  { return pStr; }
    UPInt       GetSize() const { return Size; }
    bool        IsEmpty() const { return GetSize() == 0; }
    StringDataPtr GetNextToken(char separator = ':') const;
    StringDataPtr& TrimLeft(UPInt size)
    {
        size = Alg::PMin(GetSize(), size);
        pStr += size;
        Size -= size;
        return *this;
    }
protected:
    const char* pStr;
    UPInt       Size;
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
public:
    static inline UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const UByte* data = (const UByte*) data_in;
        UPInt        h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }
    UPInt operator()(const C& data) const
    {
        unsigned char*  p = (unsigned char*) &data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class CRef>
    inline void Add(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }
private:
    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);
    struct TableType
    {
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
        inline UPInt GetHash() const            { return HashF()(*pFirst); }
    };
    struct NodeHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    inline void    Add(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Add(e);
    }
};
}
namespace Scaleform {
class MsgFormat;
class FmtResource
{
};
class Formatter : public FmtResource
{
private:
    MsgFormat*  pParentFmt;
    bool        IsConverted;
};
}
namespace Scaleform {
class SwitchFormatter : public Formatter
{
public:
    virtual void            Parse(const StringDataPtr& str);
private:
    int                      Value;
    Hash<int, StringDataPtr> StringSet;
    StringDataPtr            StrValue;
    StringDataPtr            DefaultStrValue;
};
void SwitchFormatter::Parse(const StringDataPtr& str)
{
    StringDataPtr tmpStr = str;
    StringDataPtr curStr;
    enum State {stNumber, stStr};
    State state = stNumber;
    int   valueNumber = 0;
    do
    {
        curStr = tmpStr.GetNextToken();
        tmpStr.TrimLeft(curStr.GetSize() + 1);
        if (state == stNumber)
        {
            const char* s = curStr.ToCStr();
            if (!curStr.IsEmpty() && s && isdigit(s[0]))
            {
                valueNumber = atoi(s);
                state = stStr;
            } else
            {
                DefaultStrValue = curStr;
                break;
            }
        } else
        {
            StringSet.Add(valueNumber, curStr);
            state = stNumber;
        }
    } while (!tmpStr.IsEmpty());
}
}

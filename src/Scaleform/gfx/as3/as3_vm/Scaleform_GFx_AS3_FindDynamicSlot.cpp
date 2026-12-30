#include "f4_common.h"

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;
typedef unsigned int UInt32;
typedef unsigned char UByte;

template <class C, class HashF>
struct HashsetNodeEntry
{
    SPInt NextInChain;
    C Value;

    bool IsEmpty() const throw() { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const throw() { return HashF()(Value) & maskValue; }
};

template <class C, class HashF, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    TableType* pTable;

    const Entry& E(UPInt index) const throw() { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const throw()
    {
        UPInt index = hashValue;
        const Entry* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        for (;;)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                return index;

            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    template <class K>
    SPInt findIndex(const K& key) const throw()
    {
        if (!pTable)
            return -1;
        UPInt hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    const C* Get(const K& key) const throw()
    {
        SPInt index = findIndex(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
};

template <class C, class U>
struct HashNode
{
    C First;
    U Second;

    template <class K>
    bool operator==(const K& key) const throw() { return First == key; }

    template <class HashF>
    struct NodeHashF
    {
        UPInt operator()(const HashNode& node) const throw() { return HashF()(node.First); }
        UPInt operator()(const C& key) const throw() { return HashF()(key); }
    };
};

template <class C, class U, class HashF, int SID>
class HashUncachedLH
{
public:
    typedef HashNode<C, U> NodeType;
    typedef typename NodeType::template NodeHashF<HashF> NodeHashF;
    typedef HashSetBase<NodeType, NodeHashF, HashsetNodeEntry<NodeType, NodeHashF> > ContainerType;

    ContainerType mHash;

    __forceinline const U* Get(const C& key) const throw()
    {
        const NodeType* p = mHash.Get(key);
        if (p)
            return &p->Second;
        return 0;
    }
};

template <class T, int SID, class Policy>
class ArrayLH
{
public:
    T* Data;
    UPInt Size;
    UPInt Policy;

    UPInt GetSize() const throw() { return Size; }
    const T& operator[](UPInt index) const throw() { return Data[index]; }
};

class ArrayDefaultPolicy;

namespace GFx {

class ASStringManager;
class ASString;

class ASStringNode
{
public:
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    UInt32 RefCount;
    UInt32 HashFlags;
    UPInt Size;

    void AddRef() throw() { RefCount++; }
    void Release() throw()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode() throw();
};

class ASStringManager
{
public:
    UByte Unknown00[0x40];
    ASStringNode EmptyStringNode;

    ASStringNode* GetEmptyStringNode() throw() { return &EmptyStringNode; }
    ASString CreateEmptyString() throw();
};

class ASString
{
public:
    ASStringNode* pNode;

    explicit ASString(ASStringNode* node) throw() : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) throw() : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() throw() { pNode->Release(); }

    ASStringNode* GetNode() const throw() { return pNode; }
    bool operator==(const ASString& other) const throw() { return pNode == other.pNode; }
};

inline ASString ASStringManager::CreateEmptyString() throw() { return ASString(GetEmptyStringNode()); }

namespace AS3 {

struct ASStringNodeHashFunc
{
    UPInt operator()(const ASStringNode* node) const throw() { return node->HashFlags; }
};

class StringManager
{
public:
    ASString Builtins[65];
    ASStringManager* pStringManager;

    ASString CreateEmptyString() throw() { return pStringManager->CreateEmptyString(); }
};

class CheckResult
{
public:
    CheckResult(bool result) throw() : Result(result) {}
    operator bool() const throw() { return Result; }

private:
    bool Result;
};

class Value
{
public:
    CheckResult Convert2String(ASString& result) const throw();

private:
    UInt32 Flags;
    UInt32 Bonus;
    void* pValue;
};

template <class T>
class SPtr
{
public:
    T* pObject;

    T* GetPtr() const throw() { return pObject; }
};

class GASRefCountBase;

namespace Instances { namespace fl {

class Namespace
{
public:
    UByte Unknown00[0x28];
    UByte Kind : 4;
    UByte Unknown28 : 4;
    UByte Unknown29[0xF];
    ASString Uri;

    bool operator==(const Namespace& other) const throw() { return Uri == other.Uri && Kind == other.Kind; }
};

}}

class NamespaceSet
{
public:
    UByte Unknown00[0x28];
    ArrayLH<SPtr<Instances::fl::Namespace>, 2, ArrayDefaultPolicy> Namespaces;

    const ArrayLH<SPtr<Instances::fl::Namespace>, 2, ArrayDefaultPolicy>& GetNamespaces() const throw() { return Namespaces; }
};

namespace Abc {
enum MultinameKind
{
    MN_QName = 0,
    MN_RTQName = 1,
    MN_RTQNameL = 2,
    MN_Multiname = 3
};
}

class Multiname
{
public:
    Abc::MultinameKind GetKind() const throw() { return static_cast<Abc::MultinameKind>(Kind & 3); }
    const Instances::fl::Namespace& GetNamespace() const throw() { return *reinterpret_cast<Instances::fl::Namespace*>(Obj.GetPtr()); }
    const NamespaceSet& GetNamespaceSet() const throw() { return *reinterpret_cast<NamespaceSet*>(Obj.GetPtr()); }
    const Value& GetName() const throw() { return Name; }

private:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

class SlotInfo
{
public:
    const Instances::fl::Namespace& GetNamespace() const throw() { return *pNs.GetPtr(); }

private:
    long Bits;
    long Padding01;
    SPtr<const Instances::fl::Namespace> pNs;
    void* CTraits;
    void* File;
    const void* TI;
};

class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt index) throw() : Index(static_cast<UInt32>(index)) {}
    UInt32 Get() const throw() { return Index; }

private:
    UInt32 Index;
};

class SlotContainerType
{
public:
    struct Pair
    {
        ASStringNode* Key;
        SPInt Prev;
        SlotInfo Value;
    };

    __forceinline const SPInt* FindKey(ASStringNode* key) const throw() { return KVHashSet.Get(key); }
    SPInt GetPrevSlotIndex(SPInt index) const throw() { return VArray[index].Prev; }
    const SlotInfo& operator[](AbsoluteIndex index) const throw() { return VArray[index.Get()].Value; }

private:
    UPInt Size;
    ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
    HashUncachedLH<ASStringNode*, SPInt, ASStringNodeHashFunc, 333> KVHashSet;
};

class VM
{
public:
    virtual ~VM();

    StringManager& GetStringManager() const throw() { return StringManagerRef; }

private:
    bool Initialized;
    StringManager& StringManagerRef;
};

// @f4-second-body 0x14209a4d0
__forceinline const SlotInfo* FindDynamicSlot(const SlotContainerType& sc, const ASString& name,
                                              const Instances::fl::Namespace& ns) throw()
{
    const SlotInfo* result = 0;
    const SPInt* pIndex = sc.FindKey(name.GetNode());
    if (pIndex)
    {
        for (SPInt ind = *pIndex; ind >= 0; ind = sc.GetPrevSlotIndex(ind))
        {
            const SlotInfo& si = sc[AbsoluteIndex(ind)];
            if (si.GetNamespace() == ns)
            {
                result = &si;
                break;
            }
        }
    }
    return result;
}

// src: PC_PDB_2019 0x14209a1f0
const SlotInfo* FindDynamicSlot(VM& vm, const SlotContainerType& sc, const Multiname& mn) throw()
{
    ASString name = vm.GetStringManager().CreateEmptyString();

    if (!mn.GetName().Convert2String(name))
        return 0;

    switch (mn.GetKind())
    {
    case Abc::MN_QName:
    case Abc::MN_RTQName:
        return FindDynamicSlot(sc, name, mn.GetNamespace());
    default:
        break;
    }

    const SlotInfo* result = 0;
    const ArrayLH<SPtr<Instances::fl::Namespace>, 2, ArrayDefaultPolicy>& namespaces = mn.GetNamespaceSet().GetNamespaces();
    const UPInt size = namespaces.GetSize();
    for (UPInt i = 0; i < size; ++i)
    {
        result = FindDynamicSlot(sc, name, *namespaces[i].GetPtr());
        if (result)
            break;
    }
    return result;
}

}
}
}

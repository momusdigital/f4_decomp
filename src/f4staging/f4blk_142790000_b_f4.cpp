// src/f4staging/f4blk_142790000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x14279b1b0
namespace f4m_14279b1b0 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);
    ~BSFixedString();
    static const BSFixedString& QEmptyString();
    const char* pString;
};
void* AllocateDefaultAlignedBytes(size_t auiBytes);
// Placeholders: the shared header does not declare these members yet.
extern void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);
extern void FUN_141b10d00(BSTArrayBase* apBase);
extern bool FUN_141b10f40(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiOldCapacity, uint32_t auiNewCapacity, uint32_t auiItemSize);
extern const BSFixedString DAT_14671eba0;
template <class T>
struct BSScrapArray {
    const T* begin() const
    {
        const T* first = 0;
        if (base.size)
            first = static_cast<const T*>(alloc.data);
        return first;
    }
    const T* end() const { return base.size ? static_cast<const T*>(alloc.data) + base.size : 0; }
    BSScrapArrayAllocator alloc;
    BSTArrayBase base;
};
struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    void* pScrapHeap;
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void* Allocate(unsigned int auiSize) const;
};
template <class Key, class Value, class Entry, class Alloc, int NodeBytes, int Flags>
class BSTBTreePolicy {
public:
    struct Node {
        Key keys[6];
        Node* children[7];
        uint32_t uiCount;
    };
    BSTBTreePolicy() : uiSize(0), uiMaxKeys(6), pRoot(0), pFree(0)
    {
        Node* node = static_cast<Node*>(alloc.Allocate(NodeBytes));
        node->uiCount = 0;
        node->children[0] = 0;
        pRoot = node;
    }
    ~BSTBTreePolicy();
    Alloc alloc;
    uint32_t uiSize;
    uint32_t uiMaxKeys;
    Node* pRoot;
    void* pFree;
};
template <class T>
struct BSTScrapSet {
    struct Entry {
        T key;
    };
    typedef BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Policy;
};
namespace BSScript {
    class ObjectTypeInfo;
    class IObjectProcessor {
    public:
        virtual ~IObjectProcessor();
    };
    class PropertyGroupInfo {
    public:
        PropertyGroupInfo(const BSFixedString& arName, const BSFixedString& arDocString) :
            iRefCount(0), sGroupName(arName), sDocString(arDocString), uiUserFlags(0)
        {
            FUN_141b10fd0(&PropertyNamesAlloc);
            FUN_141b10d00(&PropertyNamesBase);
        }
        ~PropertyGroupInfo();
        void* operator new(size_t auiBytes) { return AllocateDefaultAlignedBytes(auiBytes); }
        void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
        volatile long iRefCount;
        BSFixedString sGroupName;
        BSFixedString sDocString;
        uint32_t uiUserFlags;
        BSTArrayHeapAllocator PropertyNamesAlloc;
        BSTArrayBase PropertyNamesBase;
    };
    template <class T>
    class BSTSmartPointer {
    public:
        BSTSmartPointer() : pObject(0) {}
        BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
        {
            if (pObject)
                _InterlockedIncrement(&pObject->iRefCount);
        }
        ~BSTSmartPointer() { Release(pObject); }
        BSTSmartPointer& operator=(T* apObject)
        {
            T* old = pObject;
            if (apObject != old) {
                if (apObject)
                    _InterlockedIncrement(&apObject->iRefCount);
                pObject = apObject;
                Release(old);
            }
            return *this;
        }
        static void Release(T* apObject)
        {
            if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
                delete apObject;
        }
        T* pObject;
    };
    struct BSTScatterTableBaseStub {
        uint32_t unk00;
        uint32_t uiCapacity;
        uint32_t uiFree;
        uint32_t uiLastFree;
        void* pSentinel;
        void* pAllocator;
        void* pEntries;
    };
    struct BSTScrapHashMapStub {
        uint64_t unk00;
        BSTScatterTableBaseStub table;
    };
    enum ForEachResult { Stop = 0, Continue = 1 };
    namespace UnlinkedTypes {
        struct PropertyGroup;
        struct DebugInfo {
            int64_t ModificationTime;
            BSScrapArray<void*> unk08;
            BSScrapArray<PropertyGroup*> PropertyGroups;
            BSScrapArray<void*> unk48;
        };
        struct Object {
            BSFixedString sSourceFilename;
            int64_t CompilationTime;
            BSFixedString sUsername;
            BSFixedString sComputerName;
            bool bHasDebugInfo;
            DebugInfo ObjDebugInfo;
        };
    }
    namespace Internal {
        struct LinkedType {
            BSFixedString sName;
            void* pParentTypeInfo;
            BSTScrapHashMapStub UserFlagCrossRef;
            BSFixedString sDocString;
            BSTScrapHashMapStub VariablesTypes;
            BSTScrapHashMapStub VariablesFlags;
            BSTScrapHashMapStub VariableConst;
            BSTScrapHashMapStub VariableOrder;
            BSTScrapHashMapStub Properties;
            BSTScrapHashMapStub StaticFunctions;
            BSTScrapHashMapStub EmptyState;
            BSTScrapHashMapStub States;
            BSScrapArray<BSTSmartPointer<PropertyGroupInfo> > PropertyGroupsA;
        };
    }
    class LinkerProcessor : public IObjectProcessor {
    public:
        void ConvertPropertyGroupData(const UnlinkedTypes::Object& aUnlinkedClass, Internal::LinkedType& arObjectTypeInfo);
    };
}
typedef BSTScrapSet<BSFixedString>::Policy ScrapSetPolicy;
// Captures of the three lambdas of this function, called through their placeholders.
struct CollectPropertiesClosure {
    ScrapSetPolicy* pUngroupedProperties;
};
struct ConvertGroupClosure {
    BSScript::BSTSmartPointer<BSScript::PropertyGroupInfo>* pUngroupedGroup;
    BSScript::Internal::LinkedType* pObjectTypeInfo;
    ScrapSetPolicy* pUngroupedProperties;
    BSScript::LinkerProcessor* pProcessor;
    const BSScript::UnlinkedTypes::Object* pUnlinkedClass;
};
struct AddUngroupedClosure {
    BSScript::BSTSmartPointer<BSScript::PropertyGroupInfo>* pUngroupedGroup;
    BSScript::LinkerProcessor* pProcessor;
    const BSScript::UnlinkedTypes::Object* pUnlinkedClass;
};
struct AddUngroupedShim {
    AddUngroupedClosure* pFunctor;
};
extern void FUN_1427a0f70(BSScript::BSTScatterTableBaseStub* apTable, CollectPropertiesClosure* apFunctor);
extern BSScript::ForEachResult FUN_14279dc20(ConvertGroupClosure* apClosure, BSScript::UnlinkedTypes::PropertyGroup* apCurInfo);
extern BSScript::ForEachResult FUN_14279df40(AddUngroupedClosure* apClosure, const BSFixedString& arName);
extern BSScript::ForEachResult FUN_1427a1d80(ScrapSetPolicy::Node* apNode, AddUngroupedShim& arShim);
// src: PC_PDB_2019 0x14279b1b0
void BSScript::LinkerProcessor::ConvertPropertyGroupData(const UnlinkedTypes::Object& aUnlinkedClass, Internal::LinkedType& arObjectTypeInfo)
{
    if (aUnlinkedClass.bHasDebugInfo && aUnlinkedClass.ObjDebugInfo.PropertyGroups.base.size > 0) {
        ScrapSetPolicy ungroupedProperties;
        CollectPropertiesClosure collect = { &ungroupedProperties };
        FUN_1427a0f70(&arObjectTypeInfo.Properties.table, &collect);
        BSScrapArray<BSTSmartPointer<PropertyGroupInfo> >& groups = arObjectTypeInfo.PropertyGroupsA;
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&groups.alloc);
            FUN_141b10f40(&groups.base, functor, groups.alloc.capacity, aUnlinkedClass.ObjDebugInfo.PropertyGroups.base.size, 8);
        }
        BSTSmartPointer<PropertyGroupInfo> ungroupedGroup;
        ConvertGroupClosure convert = { &ungroupedGroup, &arObjectTypeInfo, &ungroupedProperties, this, &aUnlinkedClass };
        const UnlinkedTypes::PropertyGroup* const* it = aUnlinkedClass.ObjDebugInfo.PropertyGroups.begin();
        const UnlinkedTypes::PropertyGroup* const* end = aUnlinkedClass.ObjDebugInfo.PropertyGroups.end();
        for (; it != end; ++it) {
            if (FUN_14279dc20(&convert, const_cast<UnlinkedTypes::PropertyGroup*>(*it)) != Continue)
                break;
        }
        if (ungroupedProperties.uiSize > 0) {
            if (!ungroupedGroup.pObject) {
                ungroupedGroup = new PropertyGroupInfo(DAT_14671eba0, BSFixedString::QEmptyString());
                BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&groups.alloc);
                uint32_t index = groups.base.AddUninitialized(functor, groups.alloc.capacity, 8);
                if (index != 0xFFFFFFFF) {
                    BSTSmartPointer<PropertyGroupInfo>* slot = static_cast<BSTSmartPointer<PropertyGroupInfo>*>(groups.alloc.data) + index;
                    if (slot)
                        new (slot) BSTSmartPointer<PropertyGroupInfo>(ungroupedGroup);
                }
            }
            AddUngroupedClosure add = { &ungroupedGroup, this, &aUnlinkedClass };
            AddUngroupedShim shim = { &add };
            ScrapSetPolicy::Node* node = ungroupedProperties.pRoot;
            if (node) {
                uint32_t count = node->uiCount;
                if (count) {
                    ScrapSetPolicy::Node** child = node->children;
                    BSFixedString* key = node->keys;
                    for (;;) {
                        if (*child && FUN_1427a1d80(*child, shim) != Continue)
                            break;
                        if (FUN_14279df40(shim.pFunctor, *key) != Continue)
                            break;
                        ++key;
                        ++child;
                        if (--count == 0) {
                            if (*child)
                                FUN_1427a1d80(*child, shim);
                            break;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14279b1b0

// @f4 0x14279bcd0
namespace f4m_14279bcd0 {
extern const BSFixedString DAT_14671eb98; // sEmptyStateNameC

namespace BSScript {
class ObjectTypeInfo;
class LinkerProcessor;
struct ParentFunctionCheck;

class ParentTypeRef {
public:
    ParentTypeRef(const ParentTypeRef& other);
    ~ParentTypeRef();
    ObjectTypeInfo* get() const { return ptr; }

private:
    ObjectTypeInfo* ptr;
};

class ObjectTypeInfo {
public:
    enum ParentTraversalOrder { ThisTypeOnly = 2 };
    virtual ~ObjectTypeInfo();
    // ForEachStateFunction specialized for the parent-check visitor.
    int FUN_1427a1790(const BSFixedString&, ParentFunctionCheck&, ParentTraversalOrder) const;

    long refCount;
    BSFixedString sName;
    ParentTypeRef pParentTypeInfo;
};

inline ParentTypeRef::ParentTypeRef(const ParentTypeRef& other) : ptr(0)
{
    if (ObjectTypeInfo* parent = other.get()) {
        _InterlockedIncrement(&parent->refCount);
        ptr = parent;
    }
}

inline ParentTypeRef::~ParentTypeRef()
{
    ObjectTypeInfo* parent = ptr;
    if (parent && !_InterlockedDecrement(&parent->refCount))
        delete parent;
}

class LinkerProcessor {
protected:
    bool TypeCheckParents(const ObjectTypeInfo& aObjectType);
};

struct ParentFunctionCheck {
    LinkerProcessor* processor;
    ParentTypeRef& parent;
    const ObjectTypeInfo& child;
    bool& success;
};
}

// src: PC_PDB_2019 0x14279bcd0
bool BSScript::LinkerProcessor::TypeCheckParents(const ObjectTypeInfo& aObjectType)
{
    bool bsuccess = true;
    ParentTypeRef pparent(aObjectType.pParentTypeInfo);
    if (pparent.get()) {
        ParentFunctionCheck check = { this, pparent, aObjectType, bsuccess };
        aObjectType.FUN_1427a1790(DAT_14671eb98, check, ObjectTypeInfo::ThisTypeOnly);
    }
    return bsuccess;
}
}   // namespace f4m_14279bcd0

// @f4 0x14279bdb0
namespace f4m_14279bdb0 {
extern "C" const BSFixedString DAT_14671eb98;

struct BSIntrusiveRefCounted
{
    volatile long m_uiRefCount;

    void IncRef()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    long DecRef()
    {
        return _InterlockedDecrement(&m_uiRefCount);
    }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <typename T>
    static void Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRef();
        }
    }

    template <typename T>
    static void Release(T* apObject)
    {
        if (apObject && apObject->DecRef() == 0)
        {
            delete apObject;
        }
    }
};

template <typename T, typename RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* m_pObject;

    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(T* apObject) : m_pObject(apObject)
    {
        RefCount::Acquire(m_pObject);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        RefCount::Acquire(m_pObject);
    }
    ~BSTSmartPointer()
    {
        RefCount::Release(m_pObject);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = arOther.m_pObject;
            RefCount::Acquire(m_pObject);
            RefCount::Release(pOld);
        }
        return *this;
    }

    T& operator*() const { return *m_pObject; }
    operator bool() const { return m_pObject != 0; }
};

namespace BSScript
{
    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IFunction();
        virtual const BSFixedString& GetName() const = 0;
    };

    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
    };

    class ObjectTypeInfo : public IComplexType
    {
    public:
        bool GetStateFunction(
            const BSFixedString& arStateName,
            const BSFixedString& arFuncName,
            BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& arOutFunc,
            bool abCheckEmptyState) const;

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
    };

    class IObjectProcessor
    {
    public:
        virtual ~IObjectProcessor();
    };

    class LinkerProcessor : public IObjectProcessor
    {
    protected:
        bool InheritedFunctionMatch(
            const IFunction& aFunc,
            const ObjectTypeInfo& aObjectTypeInfo,
            bool abMustExist);

        bool FunctionSignaturesMatch(
            const IFunction& aFunc1,
            const IFunction& aFunc2);
    };
}

// src: PC_PDB_2019 0x14279bdb0
bool BSScript::LinkerProcessor::InheritedFunctionMatch(
    const IFunction& aFunc,
    const ObjectTypeInfo& aObjectTypeInfo,
    bool abMustExist)
{
    bool bFound = false;
    bool bMatch = false;

    BSTSmartPointer<IFunction> potherFunc;
    BSTSmartPointer<ObjectTypeInfo> pParent;
    if (aObjectTypeInfo.GetStateFunction(DAT_14671eb98, aFunc.GetName(), potherFunc, true))
    {
        bFound = true;
        bMatch = potherFunc && FunctionSignaturesMatch(aFunc, *potherFunc);
    }

    pParent = aObjectTypeInfo.pParentTypeInfo;
    if (!bFound && pParent)
    {
        bFound = bMatch = InheritedFunctionMatch(aFunc, *pParent, abMustExist);
    }

    if (abMustExist)
    {
        return bFound && bMatch;
    }

    return bFound ? bMatch : true;
}
}   // namespace f4m_14279bdb0

// @f4 0x14279bee0
namespace f4m_14279bee0 {
struct String_142796a40;

class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

struct Ident_14279bee0
{
    uint64_t value;            
};

union Slot_14279bee0
{
    uint64_t all;              
    uint32_t low;              
};

struct Comparable_14279bee0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual Ident_14279bee0* unk20(void* out) = 0;
    virtual uint32_t unk28() = 0;
    virtual void unk30(uint32_t index, BSFixedString* key, uint32_t* out) = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual bool unk48() = 0;
};

extern "C" void FUN_141b41ca0(String_142796a40*);

bool FUN_14279bee0(void* unused, Comparable_14279bee0* first, Comparable_14279bee0* second)
{
    Slot_14279bee0 slotFirst;
    Slot_14279bee0 slotSecond;
    Ident_14279bee0* identSecond = second->unk20(&slotFirst);
    Ident_14279bee0* identFirst = first->unk20(&slotSecond);

    bool same = (identSecond->value == identFirst->value)
             && (first->unk48() == second->unk48())
             && (first->unk28() == second->unk28());

    for (uint32_t index = 0; same && index < first->unk28(); ++index)
    {
        BSFixedString key;
        FUN_141b41ca0(reinterpret_cast<String_142796a40*>(&key));

        slotFirst.all = 0;
        slotSecond.all = 0;
        slotFirst.low = 0;
        slotSecond.low = 0;

        first->unk30(index, &key, &slotFirst.low);
        second->unk30(index, &key, &slotSecond.low);

        same = (slotSecond.all == slotFirst.all);
    }

    return same;
}
}   // namespace f4m_14279bee0

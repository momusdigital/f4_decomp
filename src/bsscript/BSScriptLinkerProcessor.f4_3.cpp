// Functions of bsscript/BSScriptLinkerProcessor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x14279b1b0  bsscript/BSScriptLinkerProcessor.cpp:636
namespace ns_BSScript_LinkerProcessor_ConvertPropertyGroupData {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);
    ~BSFixedString();
    static const BSFixedString& QEmptyString();
    const char* pString;
};
void* AllocateDefaultAlignedBytes(size_t auiBytes);
// Placeholders: the shared header does not declare these members yet.
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
extern void BSTArrayBase_ctor(BSTArrayBase* apBase);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiOldCapacity, uint32_t auiNewCapacity, uint32_t auiItemSize);
extern const BSFixedString sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor;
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
            BSTArrayHeapAllocator_ctor(&PropertyNamesAlloc);
            BSTArrayBase_ctor(&PropertyNamesBase);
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
extern void BSTScatterTableBase_ForEachImpl_PropertyTypeInfo(BSScript::BSTScatterTableBaseStub* apTable, CollectPropertiesClosure* apFunctor);
extern BSScript::ForEachResult BSScriptLinkerProcessor_lambda_d986a7f5_operator_call(ConvertGroupClosure* apClosure, BSScript::UnlinkedTypes::PropertyGroup* apCurInfo);
extern BSScript::ForEachResult BSScriptLinkerProcessor_lambda_3798780a_operator_call(AddUngroupedClosure* apClosure, const BSFixedString& arName);
extern BSScript::ForEachResult BSTBTreePolicy_IterateNode_lambda_3798780a(ScrapSetPolicy::Node* apNode, AddUngroupedShim& arShim);
// src: PC_PDB_2019 0x14279b1b0
void BSScript::LinkerProcessor::ConvertPropertyGroupData(const UnlinkedTypes::Object& aUnlinkedClass, Internal::LinkedType& arObjectTypeInfo)
{
    if (aUnlinkedClass.bHasDebugInfo && aUnlinkedClass.ObjDebugInfo.PropertyGroups.base.size > 0) {
        ScrapSetPolicy ungroupedProperties;
        CollectPropertiesClosure collect = { &ungroupedProperties };
        BSTScatterTableBase_ForEachImpl_PropertyTypeInfo(&arObjectTypeInfo.Properties.table, &collect);
        BSScrapArray<BSTSmartPointer<PropertyGroupInfo> >& groups = arObjectTypeInfo.PropertyGroupsA;
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&groups.alloc);
            BSTArrayBase_SetAllocSize(&groups.base, functor, groups.alloc.capacity, aUnlinkedClass.ObjDebugInfo.PropertyGroups.base.size, 8);
        }
        BSTSmartPointer<PropertyGroupInfo> ungroupedGroup;
        ConvertGroupClosure convert = { &ungroupedGroup, &arObjectTypeInfo, &ungroupedProperties, this, &aUnlinkedClass };
        const UnlinkedTypes::PropertyGroup* const* it = aUnlinkedClass.ObjDebugInfo.PropertyGroups.begin();
        const UnlinkedTypes::PropertyGroup* const* end = aUnlinkedClass.ObjDebugInfo.PropertyGroups.end();
        for (; it != end; ++it) {
            if (BSScriptLinkerProcessor_lambda_d986a7f5_operator_call(&convert, const_cast<UnlinkedTypes::PropertyGroup*>(*it)) != Continue)
                break;
        }
        if (ungroupedProperties.uiSize > 0) {
            if (!ungroupedGroup.pObject) {
                ungroupedGroup = new PropertyGroupInfo(sUngroupedPropertyGroupNameC_BSScriptLinkerProcessor, BSFixedString::QEmptyString());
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
                        if (*child && BSTBTreePolicy_IterateNode_lambda_3798780a(*child, shim) != Continue)
                            break;
                        if (BSScriptLinkerProcessor_lambda_3798780a_operator_call(shim.pFunctor, *key) != Continue)
                            break;
                        ++key;
                        ++child;
                        if (--count == 0) {
                            if (*child)
                                BSTBTreePolicy_IterateNode_lambda_3798780a(*child, shim);
                            break;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_BSScript_LinkerProcessor_ConvertPropertyGroupData

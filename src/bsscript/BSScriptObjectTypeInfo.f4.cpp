// Functions of bsscript/BSScriptObjectTypeInfo in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "BSFixedString.h"
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include "BSScrapArray.h"
#include "shared/BSTArrayConstIterator.h"

// @f4 0x1426f45d0  bsscript/BSScriptObjectTypeInfo.cpp:1416
namespace ns_BSScript_ObjectTypeInfo_ConstructObjectMemberVars {
struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

namespace BSScript {

class TypeInfo {
public:
    TypeInfo(const TypeInfo& arType) : uiRawType(arType.uiRawType) {}
    uint64_t uiRawType;
};

namespace { struct InitObjectMembersFunctor; }
class ObjectTypeInfo;

class Variable {
public:
    Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
    TypeInfo VarType;
    uint64_t uiValue;
private:
    friend class ObjectTypeInfo;
    void Assign(const Variable& arSrc);
};

class IComplexType {
public:
    virtual ~IComplexType();
    uint32_t uiRefCount;
};

struct UserFlagInfo { BSFixedString sName; };
struct VariableInfo { BSFixedString sName; TypeInfo kType; uint64_t uiPad; };
struct InitialValue { uint32_t uiVariableIndex; Variable kValue; };

class ObjectTypeInfo : public IComplexType {
public:
    enum LinkValidState { kNotLinked = 0, kCurrentlyLinking = 1, kLinkedInvalid = 2, kLinkedValid = 3 };
    enum ParentTraversalOrder { kParentsFirst = 0, kParentsLast = 1 };

    template <class F>
    BSContainer::ForEachResult ForEachVariable(F& arFunctor, ParentTraversalOrder aeOrder) const;
    BSContainer::ForEachResult BSScript_ObjectTypeInfo_ForEachVariable_InitObjectMembersFunctor(InitObjectMembersFunctor& arFunctor, ParentTraversalOrder aeOrder) const;

    void ConstructObjectMemberVars(Variable* apVars) const;

    VariableInfo* GetVariableIter() const { return reinterpret_cast<VariableInfo*>(static_cast<UserFlagInfo*>(pData) + uiUserFlagCount); }
    InitialValue* GetInitialValueIter() const { return reinterpret_cast<InitialValue*>(GetVariableIter() + uiVariableCount); }

    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
    BSFixedString sDocString;
    char kPropertyGroups[0x18];
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

namespace {
struct InitObjectMembersFunctor {
    InitObjectMembersFunctor(Variable* apVars) : pVars(apVars) {}
    __forceinline BSContainer::ForEachResult operator()(const VariableInfo& arInfo, uint64_t auiFlags) {
        __assume(auiFlags < 64);
        new (pVars) Variable(arInfo.kType);
        ++pVars;
        return BSContainer::kContinue;
    }
    Variable* pVars;
};
}

template <class F>
__forceinline BSContainer::ForEachResult ObjectTypeInfo::ForEachVariable(F& arFunctor, ParentTraversalOrder aeOrder) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (eLinkedValid == kLinkedValid) {
        if (pParentTypeInfo)
            eResult = pParentTypeInfo->BSScript_ObjectTypeInfo_ForEachVariable_InitObjectMembersFunctor(arFunctor, aeOrder);
        uint64_t uiFlagIndex = 0;
        VariableInfo* pIter = GetVariableIter();
        VariableInfo* pEnd = pIter + uiVariableCount;
        for (; pIter != pEnd && eResult == BSContainer::kContinue; ++pIter) {
            if (uiVariableUserFlagCount > 0) {
                if (uiVariableUserFlagCount < 32)
                    uiFlagIndex += uiVariableUserFlagCount;
                else
                    uiFlagIndex += 32;
                uiFlagIndex &= 0x3f;
            }
            eResult = arFunctor(*pIter, uiFlagIndex);
        }
    }
    return eResult;
}

// src: PC_PDB_2019 0x1426f45d0
void ObjectTypeInfo::ConstructObjectMemberVars(Variable* apVars) const
{
    MemoryContextScope kScope(0x14);
    InitObjectMembersFunctor functor(apVars);
    ForEachVariable(functor, kParentsFirst);
    for (const ObjectTypeInfo* pType = this; pType && pType->eLinkedValid == kLinkedValid; pType = pType->pParentTypeInfo) {
        uint32_t uiCount = pType->uiInitialValueCount;
        if (uiCount) {
            InitialValue* pIter = pType->GetInitialValueIter();
            InitialValue* pEnd = pIter + uiCount;
            for (; pIter != pEnd; ++pIter)
                apVars[pIter->uiVariableIndex].Assign(pIter->kValue);
        }
    }
}

}
}   // namespace ns_BSScript_ObjectTypeInfo_ConstructObjectMemberVars

// @f4 0x1426f4780  bsscript/BSScriptObjectTypeInfo.cpp:1345
namespace ns_BSScript_ObjectTypeInfo_GetVariableIndex {
class BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace BSScript
{
class PropertyGroupInfo;

class IComplexType
{
public:
    virtual ~IComplexType();
    unsigned int uiRefCount;
};

class ObjectTypeInfo : public IComplexType
{
public:
    unsigned int GetVariableIndex(const BSFixedString& asName) const;

private:
    // One user flag entry (8 bytes in the data block).
    struct UserFlagInfo
    {
        BSFixedString sName;
    };

    // One script variable entry (24 bytes in the data block).
    struct VariableInfo
    {
        BSFixedString sName;
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
    };

    template <class T>
    const T* BinarySearch(const T* apArray, unsigned int auiCount, const char* apName) const;

    // The data block starts with the user flags; the variables follow them.
    const UserFlagInfo* GetUserFlagIter() const { return static_cast<const UserFlagInfo*>(pData); }
    const VariableInfo* GetVariableIter() const { return reinterpret_cast<const VariableInfo*>(GetUserFlagIter() + uiUserFlagCount); }

    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
    BSFixedString sDocString;
    BSTArray<BSTSmartPointer<PropertyGroupInfo> > kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

// src: PC_PDB_2019 0x1426f4780
unsigned int ObjectTypeInfo::GetVariableIndex(const BSFixedString& asName) const
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);
    unsigned int uiIndex = (unsigned int)-1;
    for (const ObjectTypeInfo* pType = this; pType && pType->eLinkedValid == 3; pType = pType->pParentTypeInfo.pPtr)
    {
        const char* pName = asName.QString();
        const VariableInfo* pVariable = pType->BinarySearch(pType->GetVariableIter(), pType->uiVariableCount, pName);
        if (pVariable)
        {
            unsigned int uiLocalIndex = (unsigned int)(pVariable - pType->GetVariableIter());
            unsigned int uiParentCount = 0;
            for (const ObjectTypeInfo* pParent = pType->pParentTypeInfo.pPtr; pParent && pParent->eLinkedValid == 3;
                 pParent = pParent->pParentTypeInfo.pPtr)
            {
                uiParentCount += pParent->uiVariableCount;
            }
            uiIndex = uiParentCount + uiLocalIndex;
        }
    }
    return uiIndex;
}
}
}   // namespace ns_BSScript_ObjectTypeInfo_GetVariableIndex

// @f4 0x1426f74e0  bsscript/BSScriptObjectTypeInfo.cpp:446
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_ObjectTypeInfo_MergePropertyGroupsImpl {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
public:
    ~BSFixedString();
    static const BSFixedString& QEmptyString();
    void* pData;
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        T* pData = static_cast<T*>(this->data);
        if (pData) {
            for (uint32_t i = 0, n = size; i < n; ++i)
                pData[i].~T();
            this->Deallocate();
            size = 0;
        }
    }
    uint32_t GetSize() const { return size; }
    T* begin() const { if (!size) return 0; return static_cast<T*>(this->data); }
    T* end() const { if (!size) return 0; return static_cast<T*>(this->data) + size; }
    uint32_t Add(const T& arItem);
    template <class U, class A2>
    bool AppendTo(BSTArray<U, A2>& arDest) const;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0) {
            p->~T();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

// sort order for the ungrouped property names
struct lambda_129f45fbfa233876f9cae43da2d1e7ac {
    bool operator()(const BSFixedString& arA, const BSFixedString& arB) const;
};

uint32_t ArrayPartitionRecursive_lambda_6288de46(BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray, const lambda_129f45fbfa233876f9cae43da2d1e7ac& arCmp, uint32_t auiLo, uint32_t auiHi);
void ArrayQuickSortRecursive_lambda_6288de46(BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray, const lambda_129f45fbfa233876f9cae43da2d1e7ac& arCmp, uint32_t auiLo, uint32_t auiHi);

namespace BSScript { struct PropertyInfo; }

struct lambda_97faa5deb677ac3050ba9713194352dc {
    BSTArray<BSFixedString, BSTArrayHeapAllocator>& kmyProperties;
    BSContainer::ForEachResult operator()(const BSScript::PropertyInfo& arInfo) const;
};

namespace BSScript {

class PropertyGroupInfo {
public:
    ~PropertyGroupInfo();
    uint32_t uiRefCount;
    BSFixedString sGroupName;
    BSFixedString sDocString;
    uint32_t uiUserFlags;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kPropertyNames;   // 0x20
};

struct PropertyGroupData;

class IComplexType {
public:
    virtual ~IComplexType();
    uint32_t uiRefCount;
};

struct UserFlagInfo { BSFixedString sName; };
struct VariableInfo { BSFixedString sName; uint64_t uiType; uint64_t uiPad; };
struct InitialValue { uint32_t uiVariableIndex; uint64_t uiType; uint64_t uiValue; };
struct PropertyInfo { BSFixedString sName; char cRest[0x40]; };

class ObjectTypeInfo : public IComplexType {
public:
    enum LinkValidState { kNotLinked = 0, kCurrentlyLinking = 1, kLinkedInvalid = 2, kLinkedValid = 3 };
    enum ParentTraversalOrder { kParentsFirst = 0, kNoParents = 1, kParentsLast = 2 };

    struct MergePropertyGroupLambda {
        MergePropertyGroupLambda(BSTArray<BSTSmartPointer<PropertyGroupInfo>, BSTArrayHeapAllocator>& arMerged,
                                 BSTSmartPointer<PropertyGroupInfo>& arUngrouped, ParentTraversalOrder aeOrder)
            : rMerged(arMerged), rUngrouped(arUngrouped), eOrder(aeOrder) {}
        int operator()(PropertyGroupData* const& apData) const;
        BSTArray<BSTSmartPointer<PropertyGroupInfo>, BSTArrayHeapAllocator>& rMerged;
        BSTSmartPointer<PropertyGroupInfo>& rUngrouped;
        ParentTraversalOrder eOrder;
    };

    template <class F>
    BSContainer::ForEachResult ForEachProperty(F& arFunctor, ParentTraversalOrder aeTraverseParents) const;

private:
    void MergePropertyGroupsImpl(BSTArray<BSTSmartPointer<PropertyGroupInfo>, BSTArrayHeapAllocator>& arkMergedGroupInfos, ParentTraversalOrder aeTraverseParents) const;
    static void FindOrCreatePropertyGroupForMerge(BSTArray<BSTSmartPointer<PropertyGroupInfo>, BSTArrayHeapAllocator>& arkGroups,
                                                  const BSFixedString& arName, const BSFixedString& arDoc,
                                                  BSTSmartPointer<PropertyGroupInfo>& arGroup);

    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
    BSFixedString sDocString;
    BSTArray<PropertyGroupData*, BSTArrayHeapAllocator> kPropertyGroups;
    unsigned int eLinkedValid : 2;
    unsigned int bConst : 1;
    unsigned int uiUserFlagCount : 5;
    unsigned int uiVariableCount : 10;
    unsigned int uiVariableUserFlagCount : 6;
    unsigned int uiInitialValueCount : 10;
    unsigned int uiPropertyCount : 10;
    unsigned int uiStaticFunctionCount : 9;
    unsigned int uiEmptyStateMemberFunctionCount : 11;
    unsigned int uiNamedStateCount : 7;
    unsigned int uiInitialState : 7;
    void* pData;
};

extern BSFixedString sUngroupedPropertyGroupNameC_BSScriptObjectTypeInfo;   // sUngroupedPropertyGroupNameC

}

inline BSContainer::ForEachResult lambda_97faa5deb677ac3050ba9713194352dc::operator()(const BSScript::PropertyInfo& arInfo) const
{
    kmyProperties.Add(arInfo.sName);
    return BSContainer::kContinue;
}

namespace BSScript {

template <class F>
inline BSContainer::ForEachResult ObjectTypeInfo::ForEachProperty(F& arFunctor, ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    if (eLinkedValid == kLinkedValid) {
        if (aeTraverseParents == kParentsFirst && pParentTypeInfo)
            eResult = pParentTypeInfo->ForEachProperty(arFunctor, aeTraverseParents);
        // the property records follow the user flags, variables and initial values in pData
        const VariableInfo* pVariables = reinterpret_cast<const VariableInfo*>(static_cast<const UserFlagInfo*>(pData) + uiUserFlagCount);
        const InitialValue* pInitialValues = reinterpret_cast<const InitialValue*>(pVariables + uiVariableCount);
        const PropertyInfo* pIter = reinterpret_cast<const PropertyInfo*>(pInitialValues + uiInitialValueCount);
        const PropertyInfo* pEnd = pIter + uiPropertyCount;
        for (; pIter != pEnd && eResult == BSContainer::kContinue; ++pIter)
            eResult = arFunctor(*pIter);
        if (aeTraverseParents == kParentsLast && pParentTypeInfo && eResult == BSContainer::kContinue)
            eResult = pParentTypeInfo->ForEachProperty(arFunctor, aeTraverseParents);
    }
    return eResult;
}

// src: reasoned (thin wrapper over ArrayQuickSortRecursive)
template <class T, class Sorter, class Allocator>
inline void ArrayQuickSort(BSTArray<T, Allocator>& arArray, const Sorter& arCmp)
{
    uint32_t uiSize = arArray.GetSize();
    if (uiSize > 1) {
        uint32_t uiHi = uiSize - 1;
        if (0 < uiHi) {
            uint32_t uiPivot = ArrayPartitionRecursive_lambda_6288de46(arArray, arCmp, 0, uiHi);
            if (uiPivot > 0)
                ArrayQuickSortRecursive_lambda_6288de46(arArray, arCmp, 0, uiPivot - 1);
            if (uiPivot < arArray.GetSize() - 1)
                ArrayQuickSortRecursive_lambda_6288de46(arArray, arCmp, uiPivot + 1, uiHi);
        }
    }
}

// src: PC_PDB_2019 0x1426f74e0
void ObjectTypeInfo::MergePropertyGroupsImpl(BSTArray<BSTSmartPointer<PropertyGroupInfo>, BSTArrayHeapAllocator>& arkMergedGroupInfos, ParentTraversalOrder aeTraverseParents) const
{
    if (pParentTypeInfo && aeTraverseParents == kParentsFirst)
        pParentTypeInfo->MergePropertyGroupsImpl(arkMergedGroupInfos, aeTraverseParents);

    BSTSmartPointer<PropertyGroupInfo> kungroupedGroup;
    if (kPropertyGroups.GetSize() > 0) {
        MergePropertyGroupLambda kLambda(arkMergedGroupInfos, kungroupedGroup, aeTraverseParents);
        for (PropertyGroupData** pIter = kPropertyGroups.begin(), **pEnd = kPropertyGroups.end(); pIter != pEnd; ++pIter) {
            if (kLambda(*pIter) != BSContainer::kContinue)
                break;
        }
    } else if (uiPropertyCount > 0) {
        BSTArray<BSFixedString, BSTArrayHeapAllocator> kmyProperties;
        lambda_97faa5deb677ac3050ba9713194352dc kFunctor = { kmyProperties };
        ForEachProperty(kFunctor, kNoParents);
        FindOrCreatePropertyGroupForMerge(arkMergedGroupInfos, sUngroupedPropertyGroupNameC_BSScriptObjectTypeInfo, BSFixedString::QEmptyString(), kungroupedGroup);
        kmyProperties.AppendTo(kungroupedGroup->kPropertyNames);
    }

    if (kungroupedGroup) {
        ArrayQuickSort(kungroupedGroup->kPropertyNames, lambda_129f45fbfa233876f9cae43da2d1e7ac());
    }

    if (pParentTypeInfo && aeTraverseParents == kParentsLast)
        pParentTypeInfo->MergePropertyGroupsImpl(arkMergedGroupInfos, aeTraverseParents);
}

}
}   // namespace ns_BSScript_ObjectTypeInfo_MergePropertyGroupsImpl
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1426f7790  bsscript/BSScriptObjectTypeInfo.cpp:509
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_ObjectTypeInfo_FindOrCreatePropertyGroupForMerge {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* object);

    void Reset()
    {
        if (T* previous = pPtr) {
            pPtr = 0;
            if (_InterlockedDecrement(&previous->iRefCount) == 0)
                delete previous;
        }
    }

    T* get() const { return pPtr; }

private:
    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    ~BSTArray();
};

namespace BSScript {
class PropertyGroupInfo {
    friend class ObjectTypeInfo;

    PropertyGroupInfo(const BSFixedString& name, const BSFixedString& docString, uint32_t userFlags)
        : iRefCount(0), sGroupName(name), sDocString(docString), uiUserFlags(userFlags)
    {}

public:
    ~PropertyGroupInfo();

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

    long iRefCount;

private:
    BSFixedString sGroupName;
    BSFixedString sDocString;
    uint32_t uiUserFlags;
    BSTArray<BSFixedString> kProperties;
};

typedef BSTSmartPointer<PropertyGroupInfo> PropertyGroupInfoPtr;
typedef BSTArray<PropertyGroupInfoPtr> PropertyGroupInfoArray;

struct FindPropertyGroup {
    const BSFixedString& groupName;
    PropertyGroupInfoPtr& output;
};

class ObjectTypeInfo {
    static void FindOrCreatePropertyGroupForMerge(PropertyGroupInfoArray& arkMergedGroupInfos,
        const BSFixedString& asGroupName, const BSFixedString& asDocString,
        PropertyGroupInfoPtr& arkOutput);
};
}

extern "C" void BSTArray_ForEach_lambda_9091a531(BSScript::PropertyGroupInfoArray& groups,
    const BSScript::FindPropertyGroup& find);

// src: PC_PDB_2019 0x1426f7790
void BSScript::ObjectTypeInfo::FindOrCreatePropertyGroupForMerge(PropertyGroupInfoArray& arkMergedGroupInfos,
    const BSFixedString& asGroupName, const BSFixedString& asDocString,
    PropertyGroupInfoPtr& arkOutput)
{
    arkOutput.Reset();

    const FindPropertyGroup find = { asGroupName, arkOutput };
    BSTArray_ForEach_lambda_9091a531(arkMergedGroupInfos, find);
    if (!arkOutput.get()) {
        arkOutput = new PropertyGroupInfo(asGroupName, asDocString, 0);
        arkMergedGroupInfos.Add(arkOutput);
    }
}
}   // namespace ns_BSScript_ObjectTypeInfo_FindOrCreatePropertyGroupForMerge
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1426f7b60  bsscript/BSScriptObjectTypeInfo.cpp:458
namespace ns_BSScriptObjectTypeInfo_lambda_dfe4d123_operator_call {
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apMem, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class BSFixedString
{
public:
    unsigned int QLength() const;
    BSFixedString& operator=(const BSFixedString& arOther);

    const char* pData;
};

extern BSFixedString sUngroupedPropertyGroupNameC_BSScriptObjectTypeInfo;   // sUngroupedPropertyGroupNameC

// A private BSTArray: the shared header has the base types only.
template <class T, class Allocator>
class BSTArray : public BSTArrayBase
{
public:
    template <class U, class OtherAllocator>
    bool AppendTo(BSTArray<U, OtherAllocator>& arDest) const;

    Allocator kAllocator;
};

// Intrusive reference policy: the object holds its own count.
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject)
    {
        _InterlockedIncrement(&apObject->iRefCount);
    }

    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->iRefCount) == 0)
        {
            apObject->~T();
            MemoryManager::GetSingleton().Deallocate(apObject, false);
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager::Release(pPtr);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                RefManager::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    T* pPtr;
};

namespace BSScript {

class PropertyGroupInfo
{
public:
    ~PropertyGroupInfo();

    long iRefCount;
    unsigned int uiUnknown04;                    // meaning unknown
    BSFixedString sUnknown08;                    // meaning unknown
    BSFixedString sGroupName;
    unsigned int uiFlags;                        // meaning unknown
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kPropertyNames;
};

struct PropertyGroupData
{
    unsigned long long uiUnknown00;              // meaning unknown
    BSFixedString sObjectName;
    BSFixedString sGroupName;
    unsigned int uiFlags;                        // meaning unknown
    BSTArray<BSFixedString, BSTArrayHeapAllocator> kPropertyNames;
};

typedef BSTSmartPointer<PropertyGroupInfo> PropertyGroupInfoPtr;

class ObjectTypeInfo
{
private:
    static void FindOrCreatePropertyGroupForMerge(BSTArray<PropertyGroupInfoPtr, BSTArrayHeapAllocator>& akGroups,
                                                  const BSFixedString& asObjectName,
                                                  const BSFixedString& asGroupName,
                                                  PropertyGroupInfoPtr& arResult);

public:
    // src: PC_PDB_2019 0x1426f7b60
    // The PDB names this a lambda in BSScriptObjectTypeInfo.cpp; written here as a named functor with its captures.
    struct MergePropertyGroupLambda
    {
        BSTArray<PropertyGroupInfoPtr, BSTArrayHeapAllocator>* pGroups;
        PropertyGroupInfoPtr* pExistingGroup;
        int iMode;

        int operator()(PropertyGroupData* const& akNewData) const;
    };
};


int ObjectTypeInfo::MergePropertyGroupLambda::operator()(PropertyGroupData* const& akNewData) const
{
    if (akNewData)
    {
        PropertyGroupInfoPtr spFound;
        FindOrCreatePropertyGroupForMerge(*pGroups, akNewData->sObjectName, akNewData->sGroupName, spFound);
        akNewData->kPropertyNames.AppendTo(spFound.pPtr->kPropertyNames);

        if (iMode == 0)
        {
            if (akNewData->sGroupName.QLength())
                spFound.pPtr->sGroupName = akNewData->sGroupName;
            spFound.pPtr->uiFlags = akNewData->uiFlags;
        }

        if (akNewData->sObjectName.pData == sUngroupedPropertyGroupNameC_BSScriptObjectTypeInfo.pData)
            *pExistingGroup = spFound;
    }
    return true;
}

}
}   // namespace ns_BSScriptObjectTypeInfo_lambda_dfe4d123_operator_call

// @f4 0x1426f7e90  bscore/BSTArray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_BSScriptObjectTypeInfo {
// src: PC_PDB_2019 0x1426f7e90
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arSource);

    void* pData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::AppendTo<BSFixedString, BSTArrayHeapAllocator>(
    BSTArray<BSFixedString, BSTArrayHeapAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_BSScriptObjectTypeInfo
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1426f81a0  bscore/BSCoreUtils.h:112
namespace ns_BSSwap_BSScript_ObjectTypeInfo_PropertyInfo {
// A script function object with an intrusive reference count.
class ScriptFunction
{
public:
    void** vftable;          // 0x00
    volatile long refCount;  // 0x08
};

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);

    const char* data;
};

class ScriptFunctionPtr
{
public:
    ScriptFunction* pPtr;

    ScriptFunctionPtr() : pPtr(nullptr) {}
    ~ScriptFunctionPtr()
    {
        ScriptFunction* ptr = pPtr;
        if (ptr != nullptr && _InterlockedDecrement(&ptr->refCount) == 0)
            ((void (__fastcall *)(ScriptFunction*, int))ptr->vftable[0])(ptr, 1);
    }
};

namespace BSScript
{
    class PropertyTypeInfo
    {
    public:
        BSFixedString sParentObjName;    // 0x00
        BSFixedString sPropertyName;     // 0x08
        uint64_t kType;                  // 0x10
        uint64_t ePermissions;           // 0x18
        ScriptFunctionPtr kGetFunction;  // 0x20
        ScriptFunctionPtr kSetFunction;  // 0x28
        uint64_t uiAutoVarIndex;         // 0x30
        BSFixedString sDocString;        // 0x38

        PropertyTypeInfo();
        PropertyTypeInfo(const PropertyTypeInfo& other);
        PropertyTypeInfo& operator=(const PropertyTypeInfo& other);
    };

    struct ObjectTypeInfo
    {
        struct PropertyInfo
        {
            BSFixedString name;
            PropertyTypeInfo info;
        };
    };
}

// src: PC_PDB_2019 0x1426f81a0
template <typename T>
void BSSwap(T& at1, T& at2)
{
    T temp(at2);
    at2 = at1;
    at1 = temp;
}

template void BSSwap<BSScript::ObjectTypeInfo::PropertyInfo>(
    BSScript::ObjectTypeInfo::PropertyInfo& at1, BSScript::ObjectTypeInfo::PropertyInfo& at2);
}   // namespace ns_BSSwap_BSScript_ObjectTypeInfo_PropertyInfo

// @f4 0x1426f9290  bsscript/BSScriptObjectTypeInfo.cpp:1498
namespace ns_BSScript_ObjectTypeInfo_QuickSortRecursive_NamedStateInfo {
class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString&);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
};
extern char const* BSFixedString_QString(BSFixedString const* self);
extern void BSSwap_BSScript_ObjectTypeInfo_NamedStateInfo(void* at1, void* at2);

namespace BSScript {
class ObjectTypeInfo {
public:
    struct NamedStateInfo {
        BSFixedString name;
        unsigned memberFunctionCount : 9;
        unsigned memberFunctionOffset : 23;
    };
private:
    template<class T> void QuickSortRecursive(T* apBase, unsigned auiCount);
};

template<>
// src: PC_PDB_2019 0x1426f9290
void ObjectTypeInfo::QuickSortRecursive< ObjectTypeInfo::NamedStateInfo >(NamedStateInfo* apBase, unsigned auiCount)
{
    if (auiCount == 2) {
        const char* leftName = BSFixedString_QString(&apBase[0].name);
        const char* rightName = BSFixedString_QString(&apBase[1].name);
        if (_stricmp(leftName, rightName) > 0)
            BSSwap_BSScript_ObjectTypeInfo_NamedStateInfo(apBase, apBase + 1);
        return;
    }

    NamedStateInfo* middle = apBase + static_cast<int>(auiCount / 2);
    const char* pivot = BSFixedString_QString(&middle->name);
    BSSwap_BSScript_ObjectTypeInfo_NamedStateInfo(apBase, middle);
    NamedStateInfo* left = apBase + 1;
    NamedStateInfo* right = apBase + auiCount - 1;
    for (;;) {
        while (_stricmp(pivot, BSFixedString_QString(&right->name)) < 0)
            --right;
        while (left < right && _stricmp(pivot, BSFixedString_QString(&left->name)) > 0)
            ++left;
        if (left >= right)
            break;
        NamedStateInfo temporary(*right);
        *right = *left;
        *left = temporary;
    }
    BSSwap_BSScript_ObjectTypeInfo_NamedStateInfo(apBase, right);
    unsigned partition = static_cast<unsigned>(right - apBase);
    if (partition >= 2)
        QuickSortRecursive(apBase, partition);
    if (auiCount - partition > 2)
        QuickSortRecursive(apBase + partition + 1, auiCount - partition - 1);
}
}
}   // namespace ns_BSScript_ObjectTypeInfo_QuickSortRecursive_NamedStateInfo

// @f4 0x1426f95e0  bsscript/BSScriptObjectTypeInfo.cpp:1498
namespace ns_BSScript_ObjectTypeInfo_QuickSortRecursive_VariableInfo {
class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString&);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
};
extern char const* BSFixedString_QString(BSFixedString const* self);
extern void BSSwap_BSScript_ObjectTypeInfo_VariableInfo(void* at1, void* at2);

namespace BSScript {
class ObjectTypeInfo {
public:
    struct VariableInfo {
        BSFixedString name;
        unsigned __int64 type;
        bool isConst;
    };
private:
    template<class T> void QuickSortRecursive(T* apBase, unsigned auiCount);
};

template<>
// src: PC_PDB_2019 0x1426f95e0
void ObjectTypeInfo::QuickSortRecursive< ObjectTypeInfo::VariableInfo >(VariableInfo* apBase, unsigned auiCount)
{
    if (auiCount == 2) {
        const char* leftName = BSFixedString_QString(&apBase[0].name);
        const char* rightName = BSFixedString_QString(&apBase[1].name);
        if (_stricmp(leftName, rightName) > 0)
            BSSwap_BSScript_ObjectTypeInfo_VariableInfo(apBase, apBase + 1);
        return;
    }

    int midpoint = auiCount / 2;
    const char* pivot = BSFixedString_QString(&apBase[midpoint].name);
    BSSwap_BSScript_ObjectTypeInfo_VariableInfo(apBase, &apBase[midpoint]);
    VariableInfo* left = apBase + 1;
    VariableInfo* right = apBase + auiCount - 1;
    for (;;) {
        while (_stricmp(pivot, BSFixedString_QString(&right->name)) < 0)
            --right;
        while (left < right && _stricmp(pivot, BSFixedString_QString(&left->name)) > 0)
            ++left;
        if (left >= right)
            break;
        VariableInfo temporary(*right);
        *right = *left;
        *left = temporary;
    }
    BSSwap_BSScript_ObjectTypeInfo_VariableInfo(apBase, right);
    unsigned partition = static_cast<unsigned>(right - apBase);
    if (partition >= 2)
        QuickSortRecursive(apBase, partition);
    if (auiCount - partition > 2)
        QuickSortRecursive(apBase + partition + 1, auiCount - partition - 1);
}
}
}   // namespace ns_BSScript_ObjectTypeInfo_QuickSortRecursive_VariableInfo

// @f4 0x1426fa200
namespace ns_BSScript_ObjectTypeInfo_PropertyInfo_dtor {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

namespace BSScript {

class IFunction {
public:
    virtual ~IFunction();
    volatile long refCount;
};

template <class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* ptr = pPtr;
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }

    T* pPtr;
};

struct PropertyTypeInfo {
    BSFixedString parentObjName;
    BSFixedString propertyName;
    uint64_t type;
    uint64_t pad18;
    BSTSmartPointer<IFunction> getFunction;
    BSTSmartPointer<IFunction> setFunction;
    uint64_t autoVarIndex;
    BSFixedString docString;
};

class ObjectTypeInfo {
public:
    struct PropertyInfo {
        ~PropertyInfo();

        BSFixedString name;
        PropertyTypeInfo info;
    };
};

// src: PC_PDB_2019 0x1426fa200
ObjectTypeInfo::PropertyInfo::~PropertyInfo() {
}

} // namespace BSScript
}   // namespace ns_BSScript_ObjectTypeInfo_PropertyInfo_dtor

// @f4 0x1426fab10  bscore/BSTArray.inl:616
namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BSScriptObjectTypeInfo {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add();
};

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019
    BSFixedString();

    uint64_t pData;
};

// src: PC_PDB_2019 0x1426fab10
template <>
uint32_t BSTArray<BSFixedString, BSScrapArrayAllocator>::Add()
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSFixedString));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSFixedString*>(data) + index) BSFixedString();
    }
    return index;
}
}   // namespace ns_BSTArray_BSFixedString_BSScrapArrayAllocator_Add_BSScriptObjectTypeInfo

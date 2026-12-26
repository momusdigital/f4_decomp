// src/f4staging/f4blk_1426f0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSFixedString.h"
#include <new>
#include "BSTArray.h"

// @f4 0x1426f45d0
namespace f4m_1426f45d0 {
struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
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
    BSContainer::ForEachResult FUN_1426f8c00(InitObjectMembersFunctor& arFunctor, ParentTraversalOrder aeOrder) const;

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
            eResult = pParentTypeInfo->FUN_1426f8c00(arFunctor, aeOrder);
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
}   // namespace f4m_1426f45d0

// @f4 0x1426f4780
namespace f4m_1426f4780 {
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
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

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
}   // namespace f4m_1426f4780

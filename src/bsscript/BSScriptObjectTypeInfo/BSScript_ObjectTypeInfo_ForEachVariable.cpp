#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_TypeInfo.h"
#include "BSTArray_inst.h"
#include <new>

class BSBitReader {
public:
    const uint64_t* words;
    size_t bitOffset;

    uint64_t Read(size_t width) {
        const size_t end = bitOffset + width;
        uint64_t value = words[0] >> bitOffset;
        if (end > 64)
            value += words[1] << (64 - bitOffset);
        bitOffset = end & 63;
        words += end >> 6;
        return value & ((uint64_t(1) << width) - 1);
    }
    unsigned Read32() {
        const size_t end = bitOffset + 32;
        uint64_t value = words[0] >> bitOffset;
        if (end > 64)
            value += words[1] << (64 - bitOffset);
        bitOffset = end & 63;
        words += end >> 6;
        return unsigned(value);
    }
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace BSScript {
using BSContainer::ForEachResult;
using BSContainer::kContinue;

class IComplexType : public BSIntrusiveRefCounted {
public:
    virtual ~IComplexType();
    virtual TypeInfo::RawType GetRawType() const = 0;
};

class Variable {
public:
    explicit Variable(const TypeInfo& type) : varType(type) {}
    TypeInfo varType;
    union Value {
        Variable* pointer;
        uint64_t bits;
        Value() : pointer(0) {}
    } value;
};

namespace {
class InitObjectMembersFunctor {
public:
    ForEachResult operator()(const BSFixedString&, const TypeInfo& type, unsigned int, bool) {
        new (current) Variable(type);
        ++current;
        return kContinue;
    }
    Variable* current;
};
}

class PropertyGroupInfo;
class ObjectTypeInfo : public IComplexType {
public:
    enum ParentTraversalOrder { kParentsFirst, kNoParents, kParentsLast };
    struct VariableInfo {
        BSFixedString sName;
        TypeInfo type;
        bool bConst;
    };
    const VariableInfo* QVariables() const {
        return reinterpret_cast<const VariableInfo*>(static_cast<const uint64_t*>(pData) + uiUserFlagCount);
    }
    const void* QVariableUserFlags() const {
        // Sizes below are in words of the packed type-data buffer.
        return (QVariables() + uiVariableCount)
            + 3 * uiInitialValueCount + 9 * uiPropertyCount + uiStaticFunctionCount
            + uiEmptyStateMemberFunctionCount + 2 * uiNamedStateCount;
    }

    template<class Functor>
    ForEachResult ForEachVariable(Functor& arFunctor, ParentTraversalOrder aeTraverseParents) const;
    BSFixedString sName;
    // Traversal reads the stored parent pointer without acquiring a reference.
    ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    // Only the array layout is needed to reach the packed counts.
    BSTArray<PropertyGroupInfo*, BSTArrayHeapAllocator> kPropertyGroups;
    unsigned eLinkedValid : 2;
    unsigned bConst : 1;
    unsigned uiUserFlagCount : 5;
    unsigned uiVariableCount : 10;
    unsigned uiVariableUserFlagCount : 6;
    unsigned uiInitialValueCount : 10;
    unsigned uiPropertyCount : 10;
    unsigned uiStaticFunctionCount : 9;
    unsigned uiEmptyStateMemberFunctionCount : 11;
    unsigned uiNamedStateCount : 7;
    unsigned uiInitialState : 7;
    void* pData;
};

// src: PC_PDB_2019 0x1426f8c00
template<class Functor>
ForEachResult ObjectTypeInfo::ForEachVariable(
    Functor& arFunctor, ParentTraversalOrder aeTraverseParents) const
{
    ForEachResult result = kContinue;
    if (eLinkedValid == 3) {
        if (aeTraverseParents == kParentsFirst && pParentTypeInfo)
            result = pParentTypeInfo->ForEachVariable(arFunctor, aeTraverseParents);
        BSBitReader flags = { static_cast<const uint64_t*>(QVariableUserFlags()), 0 };
        const VariableInfo* var = QVariables();
        const VariableInfo* end = var + uiVariableCount;
        for (; var != end && result == kContinue; ++var) {
            unsigned userFlags = 0;
            if (uiVariableUserFlagCount > 0) {
                if (uiVariableUserFlagCount < 32)
                    userFlags = unsigned(flags.Read(uiVariableUserFlagCount));
                else
                    userFlags = flags.Read32();
            }
            result = arFunctor(var->sName, var->type, userFlags, var->bConst);
        }
        if (aeTraverseParents == kParentsLast && pParentTypeInfo && result == kContinue)
            result = pParentTypeInfo->ForEachVariable(arFunctor, aeTraverseParents);
    }
    return result;
}
template ForEachResult ObjectTypeInfo::ForEachVariable<InitObjectMembersFunctor>(
    InitObjectMembersFunctor&, ParentTraversalOrder) const;
}

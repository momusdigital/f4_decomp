#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScript_TypeInfo.h"

namespace BSContainer
{
    enum ForEachResult
    {
        BS_STOP = 0,
        BS_CONTINUE = 1
    };
}

namespace BSScript
{
    namespace Internal
    {
        class WritableStringTable
        {
        public:
            void AddToStringTable(const BSFixedString& arString);
        };
    }

    bool TypeAsString(const TypeInfo& arType, BSFixedString& arString);

    class IComplexType
    {
    public:
        uint64_t uiVtable;
        uint64_t uiRefCount;
    };

    class ObjectTypeInfo : public IComplexType
    {
    public:
        enum ParentTraversalOrder
        {
            kParentsFirst = 0,
            kNoParents = 1,
            kParentsLast = 2
        };

        struct UserFlagInfo
        {
            uint64_t uData;
        };

        struct VariableInfo
        {
            BSFixedString sName;
            TypeInfo kType;
            uint64_t uUserFlags;
        };

        BSFixedString sName;
        ObjectTypeInfo* pParentTypeInfo;
        BSFixedString sDocString;
        uint64_t kPropertyGroups[3];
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

        template <typename T>
        BSContainer::ForEachResult ForEachVariable(T& arFunctor, ParentTraversalOrder aeTraverseParents) const;
    };
}

struct lambda_7c11f344ebd99a45ac3aa48b25bd7c6b
{
    BSScript::Internal::WritableStringTable* pStringTable;

    BSContainer::ForEachResult operator()(const BSFixedString& arName, const BSScript::TypeInfo& arType, const uint64_t&) const
    {
        BSScript::Internal::WritableStringTable* pTable = pStringTable;
        pTable->AddToStringTable(arName);
        BSFixedString sType;
        BSScript::TypeAsString(arType, sType);
        pTable->AddToStringTable(sType);
        return BSContainer::BS_CONTINUE;
    }
};

// src: PC_PDB_2019 0x142712790
template <>
BSContainer::ForEachResult BSScript::ObjectTypeInfo::ForEachVariable<lambda_7c11f344ebd99a45ac3aa48b25bd7c6b>(
    lambda_7c11f344ebd99a45ac3aa48b25bd7c6b& arFunctor,
    ParentTraversalOrder aeTraverseParents) const
{
    BSContainer::ForEachResult eResult = BSContainer::BS_CONTINUE;
    if (eLinkedValid == 3)
    {
        if (aeTraverseParents == kParentsFirst && pParentTypeInfo)
        {
            eResult = pParentTypeInfo->ForEachVariable(arFunctor, aeTraverseParents);
        }

        const VariableInfo* pStart = reinterpret_cast<const VariableInfo*>(
            reinterpret_cast<const UserFlagInfo*>(pData) + uiUserFlagCount);
        const VariableInfo* pEnd = pStart + uiVariableCount;
        size_t uiFlagBitOffset = 0;
        const uint64_t* pFlagBits = reinterpret_cast<const uint64_t*>(pEnd);

        for (const VariableInfo* pCur = pStart; pCur != pEnd && eResult == BSContainer::BS_CONTINUE; ++pCur)
        {
            uint64_t uUserFlags = 0;
            if (uiVariableUserFlagCount > 0)
            {
                size_t uiNextBitOffset;
                if (uiVariableUserFlagCount < 32)
                {
                    uiNextBitOffset = uiFlagBitOffset + uiVariableUserFlagCount;
                }
                else
                {
                    uiNextBitOffset = uiFlagBitOffset + 32;
                }
                if (uiNextBitOffset >= 64)
                {
                    ++pFlagBits;
                    uUserFlags = *pFlagBits;
                }
                uiFlagBitOffset = uiNextBitOffset & 63;
            }
            eResult = arFunctor(pCur->sName, pCur->kType, uUserFlags);
        }

        if (aeTraverseParents == kParentsLast && pParentTypeInfo && eResult == BSContainer::BS_CONTINUE)
        {
            eResult = pParentTypeInfo->ForEachVariable(arFunctor, aeTraverseParents);
        }
    }
    return eResult;
}

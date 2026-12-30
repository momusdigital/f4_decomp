#include "f4_common.h"
#include "BSTArray_inst.h"

// src: PC_PDB_2019 0x1426f3450 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout names of the stand-in types; untouched
// ranges are gaps named by their offset)

#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_TypeInfo.h"

namespace BSScript
{
    class IComplexType;
    class IFunction;
    class ObjectTypeInfo;
    class PropertyGroupInfo;

    // src: PDB 1.10.155 (class IComplexType, its base and virtual slots; the size, 0x10)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual TypeInfo::RawType GetRawType() const = 0;
    };

    // src: PDB 1.10.155 (class Variable, its members; the size, 0x10)
    class Variable
    {
    public:
        TypeInfo VarType;
        unsigned __int64 uiValue;
    };
}

// src: PDB 1.10.155 (the intrusive-refcount policy template)
template <class T> struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template BSTSmartPointer, its member pPtr and the dereference)
template <class T, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer();
    BSTSmartPointer(T* apPtr);
    BSTSmartPointer(const BSTSmartPointer& arPtr);
    ~BSTSmartPointer();

    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr);
    const BSTSmartPointer& operator=(T* apPtr);

    T* operator->() const { return pPtr; }
    operator void*() const { return pPtr; }

    T* pPtr;
};

namespace BSScript
{
    // src: PDB 1.10.155 (class PropertyTypeInfo, its nested enumeration and members; the size, 0x40)
    class PropertyTypeInfo
    {
    public:
        enum Permissions
        {
        };

        BSFixedString sParentObjName;
        BSFixedString sPropertyName;
        TypeInfo kType;
        Permissions ePermissions;
        uint8_t unknown01c[4];
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kGetFunction;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> kSetFunction;
        unsigned int uiAutoVarIndex;
        unsigned int uiUserFlags;
        BSFixedString sDocString;
    };

    // src: PDB 1.10.155 (class ObjectTypeInfo, its base, members, the nested structs, the methods QVariables,
    // QInitialValues, QProperties, QStaticFunctions, QEmptyStateMemberFunctions, QNamedStates, QVariableUserFlags,
    // BinarySearch, FindLinkedVariable and GetVariableUserFlags; the size, 0x58)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        struct UserFlagInfo
        {
            unsigned __int64 uiData;
        };

        struct VariableInfo
        {
            BSFixedString name;
            TypeInfo type;
            bool isConst;
            uint8_t unknown011[7];
        };

        struct InitialValueInfo
        {
            unsigned int uiVariableIndex;
            uint8_t unknown004[4];
            Variable initialValue;
        };

        struct PropertyInfo
        {
            BSFixedString name;
            PropertyTypeInfo info;
        };

        struct NamedStateInfo
        {
            BSFixedString name;
            unsigned int uiMemberFunctionCount : 9;
            unsigned int uiMemberFunctionOffset : 23;
            uint8_t unknown00c[4];
        };

        virtual ~ObjectTypeInfo();
        virtual TypeInfo::RawType GetRawType() const;

        const VariableInfo* QVariables() const
        {
            return reinterpret_cast<const VariableInfo*>(reinterpret_cast<const UserFlagInfo*>(pData) +
                                                          uiUserFlagCount);
        }

        const InitialValueInfo* QInitialValues() const
        {
            return reinterpret_cast<const InitialValueInfo*>(QVariables() + uiVariableCount);
        }

        const PropertyInfo* QProperties() const
        {
            return reinterpret_cast<const PropertyInfo*>(QInitialValues() + uiInitialValueCount);
        }

        const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* QStaticFunctions() const
        {
            return reinterpret_cast<const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>*>(QProperties() + uiPropertyCount);
        }

        const BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>* QEmptyStateMemberFunctions() const
        {
            return QStaticFunctions() + uiStaticFunctionCount;
        }

        const NamedStateInfo* QNamedStates() const
        {
            return reinterpret_cast<const NamedStateInfo*>(QEmptyStateMemberFunctions() + uiEmptyStateMemberFunctionCount);
        }

        const void* QVariableUserFlags() const
        {
            return QNamedStates() + uiNamedStateCount;
        }

        unsigned int GetVariableUserFlags(const BSFixedString& asName, bool abCheckValid) const;

    private:
        template <class T>
        const T* BinarySearch(const T* apBase, unsigned int auiCount, const char* asName) const;

        const VariableInfo* FindLinkedVariable(const char* aspName) const
        {
            return BinarySearch(QVariables(), uiVariableCount, aspName);
        }

    public:
        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
        BSFixedString sDocString;
        BSTArray<BSTSmartPointer<PropertyGroupInfo, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
            kPropertyGroups;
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
}

// src: PC_PDB_2019 0x1426f3450
unsigned int BSScript::ObjectTypeInfo::GetVariableUserFlags(const BSFixedString& asName, bool abCheckValid) const
{
    unsigned int uiResult = 0;
    if ((eLinkedValid == 3 || (!abCheckValid && eLinkedValid == 2)) && uiVariableUserFlagCount)
    {
        const VariableInfo* pVariable = FindLinkedVariable(asName.QString());
        if (pVariable)
        {
            unsigned int uiIndex = static_cast<unsigned int>(pVariable - QVariables());
            const unsigned __int64* pFlagWords = reinterpret_cast<const unsigned __int64*>(QVariableUserFlags());
            unsigned __int64 uiBit = uiIndex * uiVariableUserFlagCount;
            const unsigned __int64* pWords = pFlagWords + (uiBit >> 6);
            unsigned __int64 uiShift = uiBit & 63;
            if (uiVariableUserFlagCount == 32)
            {
                unsigned __int64 uiValue = pWords[0] >> uiShift;
                if (uiShift + 32 > 64)
                    uiValue += pWords[1] << (64 - uiShift);
                uiResult = static_cast<unsigned int>(uiValue);
            }
            else
            {
                unsigned __int64 uiWidth = uiVariableUserFlagCount;
                unsigned __int64 uiValue = pWords[0] >> uiShift;
                if ((uiBit & 63) + uiWidth > 64)
                    uiValue += pWords[1] << (64 - uiShift);
                uiResult = static_cast<unsigned int>(uiValue) & static_cast<unsigned int>((1ull << uiWidth) - 1);
            }
        }
    }
    return uiResult;
}

#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScript_IVirtualMachine.h"

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSScript
{
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
        virtual unsigned int GetRawType() const = 0;
    };

    class ObjectTypeInfo : public IComplexType
    {
    public:
        const BSFixedString& GetName() const { return Name; }

        BSFixedString Name;
    };

    class Variable;
}

unsigned int BSScript_TypeInfo_GetRawType(const BSScript::TypeInfo* apType);
void BSScript_Variable_Cleanup(BSScript::Variable* apVariable);
unsigned int BSScript_ObjectTypeInfo_GetVariableIndex(const BSScript::ObjectTypeInfo* apType, const BSFixedString& arName);

namespace BSScript
{
    enum
    {
        kRawInt = 3,
        kRawFloat = 4,
        kRawBool = 5,
        kRawArrayStart = 11,
        kRawArrayEnd = 17,
        kRawComplexStart = 18
    };

    class Variable
    {
    public:
        // Starts as the empty type with no value.
        Variable()
        {
            VarType.uData = 0;
            *reinterpret_cast<unsigned int*>(&VarType.uData) = 0;
            Data.pPointer = 0;
        }
        void Cleanup() { BSScript_Variable_Cleanup(this); }

        // Array types are a raw-type range, or a complex type pointer with its low bit set.
        bool IsArray() const
        {
            const unsigned int uiRaw = static_cast<unsigned int>(VarType.uData);
            return (uiRaw - kRawArrayStart <= kRawArrayEnd - kRawArrayStart) || ((static_cast<unsigned char>(uiRaw) & 1) != 0);
        }
        IComplexType* GetComplexType() const
        {
            return reinterpret_cast<IComplexType*>(IsArray() ? (VarType.uData & ~1ull) : VarType.uData);
        }
        unsigned int GetRawType() const
        {
            const unsigned int uiRaw = static_cast<unsigned int>(VarType.uData);
            if (uiRaw < kRawComplexStart)
                return uiRaw;
            return GetComplexType()->GetRawType() + (IsArray() ? 10 : 0);
        }
        int GetSInt() const { return BSScript_TypeInfo_GetRawType(&VarType) == kRawInt ? Data.iInt : 0; }
        float GetFloat() const { return BSScript_TypeInfo_GetRawType(&VarType) == kRawFloat ? Data.fFloat : 0.0f; }
        bool GetBool() const
        {
            bool bValue = false;
            if (BSScript_TypeInfo_GetRawType(&VarType) == kRawBool)
                bValue = Data.pPointer != 0;
            return bValue;
        }

        TypeInfo VarType;
        union
        {
            int iInt;
            float fFloat;
            void* pPointer;
        } Data;
    };
}

// src: PC_PDB_2019 0x1404da810
bool FindAndConvertPapyrusVariableValue(unsigned __int64 ahObj,
                   const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apObjType,
                   const BSFixedString& asVarName, BSScript::IVirtualMachine& arkVM, float& arfValue)
{
    bool bFound = false;
    arfValue = 0.0f;
    const unsigned int uiIndex = BSScript_ObjectTypeInfo_GetVariableIndex(apObjType.pPtr, asVarName);
    if (uiIndex != 0xFFFFFFFF)
    {
        BSScript::Variable vardata;
        if (arkVM.GetVariableValue(ahObj, apObjType->GetName(), uiIndex, vardata))
        {
            switch (vardata.GetRawType())
            {
            case BSScript::kRawInt:
                arfValue = static_cast<float>(vardata.GetSInt());
                break;
            case BSScript::kRawFloat:
                arfValue = vardata.GetFloat();
                break;
            case BSScript::kRawBool:
                if (vardata.GetBool())
                    arfValue = 1.0f;
                break;
            }
        }
        vardata.Cleanup();
        bFound = true;
    }
    return bFound;
}
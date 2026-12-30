// Functions of bsscript/BSScriptBoundScript in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1426fe0a0  bsscript/BSScriptBoundScript.cpp:564
namespace BSScript
{
    class BoundScript
    {
    public:
        enum DiffType
        {
            kDiff_None = 0,
            kDiff_Added = 1,
            kDiff_Changed = 2,
            kDiff_Removed = 3
        };

        class SimpleValue;


        class SimpleValue
        {
        public:
            bool operator==(const SimpleValue& arOther) const;

            bool IsArray() const { return eType - 0xb <= 6; }
            uint32_t GetArraySize() const { uint32_t uiSize = 0; if (IsArray()) uiSize = data.Array.uiSize; return uiSize; }
            uint32_t GetStructSize() const { uint32_t uiSize = 0; if (eType == 7) uiSize = data.Struct.uiSize; return uiSize; }

            struct StructEntry;

            unsigned int eType : 16;
            DiffType eDiffType : 16;
            union
            {
                uint64_t uiValue;
                int32_t iValue;
                float fValue;
                bool bValue;
                struct
                {
                    uint32_t uiSize;
                    uint64_t* pValues;
                } Array;
                struct
                {
                    uint32_t uiSize;
                    SimpleValue* pValues;
                } ArrayOfStruct;
                struct
                {
                    uint32_t uiSize;
                    StructEntry* pEntries;
                } Struct;
            } data;
        };

    };

    struct BoundScript::SimpleValue::StructEntry
    {
        uint64_t key;
        SimpleValue value;
    };
}

// src: PC_PDB_2019 0x1426fe0a0
bool BSScript::BoundScript::SimpleValue::operator==(const SimpleValue& arOther) const
{
    bool bResult = eType == arOther.eType;
    if (bResult)
    {
        if (eDiffType != arOther.eDiffType)
        {
            if (eDiffType == kDiff_Removed || arOther.eDiffType == kDiff_Removed)
                bResult = false;
            else
                bResult = true;
        }
        else if (eDiffType == kDiff_Removed)
        {
             return bResult;
        }
        if (bResult)
        {
        if (eType >= 0xb && eType <= 0x11)
        {
            uint32_t uiSize = GetArraySize();
            bResult = uiSize == arOther.GetArraySize();
            for (uint32_t i = 0; bResult && i < uiSize; ++i)
            {
                if (eType == 0xb)
                    bResult = data.Array.pValues[i] == arOther.data.Array.pValues[i];
                else if (eType == 0x11)
                    bResult = data.ArrayOfStruct.pValues[i] == arOther.data.ArrayOfStruct.pValues[i];
                else
                    bResult = data.Array.pValues[i] == arOther.data.Array.pValues[i];
            }
        }
        else
        {
            switch (eType)
            {
            case 1:
            case 2:
                bResult = data.uiValue == arOther.data.uiValue;
                break;
            case 3:
                bResult = data.iValue == arOther.data.iValue;
                break;
            case 4:
                bResult = data.fValue == arOther.data.fValue;
                break;
            case 5:
                bResult = data.bValue == arOther.data.bValue;
                break;
            case 7:
            {
                uint32_t uiSize = GetStructSize();
                bResult = uiSize == arOther.GetStructSize();
                for ( uint32_t  i = 0; bResult && i < uiSize; ++i)
                {
                     const StructEntry& a = data.Struct.pEntries[i];
                    const StructEntry& b = arOther.data.Struct.pEntries[i];
                    bResult = a.key == b.key && a.value == b.value;

                }
                break;
            }
            }
        }
        }
    }
    return bResult;
}

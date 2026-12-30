// Functions of game/interface/menus/ButtonBarMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x140b078a0  Scaleform/src/gfx/gfx_player.h:872
namespace Scaleform
{
    int SFwcscmp(const wchar_t* s1, const wchar_t* s2);

    namespace GFx
    {
        class Value
        {
        public:
            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = VTC_ConvertBit | 0x0F,
            };

            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_Null = 0x01,
                VT_Boolean = 0x02,
                VT_Int = 0x03,
                VT_UInt = 0x04,
                VT_Number = 0x05,
                VT_String = 0x06,
                VT_StringW = 0x07,
                VT_Object = 0x08,
                VT_Array = 0x09,
                VT_DisplayObject = 0x0A,
                VT_Closure = 0x0B,
            };

            union ValueUnion
            {
                int32_t IValue;
                uint32_t UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            class ObjectInterface;

            ObjectInterface* pObjectInterface;
            ValueType Type;
            ValueUnion mValue;
            uint64_t DataAux;

            ValueType GetType() const
            {
                return static_cast<ValueType>(Type & VTC_TypeMask);
            }

            bool IsManagedValue() const
            {
                return (Type & VTC_ManagedBit) != 0;
            }

            const char* GetString() const
            {
                return IsManagedValue() ? *mValue.pStringManaged : mValue.pString;
            }

            bool operator==(const Value& other) const;
        };

        // src: PC_PDB_2019 0x140b078a0
        bool Value::operator==(const Value& other) const
        {
            if (GetType() != other.GetType())
            {
                return false;
            }

            switch (GetType())
            {
            case VT_Undefined:
            case VT_Null:
                return true;
            case VT_Boolean:
                return mValue.BValue == other.mValue.BValue;
            case VT_Int:
                return mValue.IValue == other.mValue.IValue;
            case VT_UInt:
                return mValue.UIValue == other.mValue.UIValue;
            case VT_Number:
                return mValue.NValue == other.mValue.NValue;
            case VT_String:
                return strcmp(GetString(), other.GetString()) == 0;
            case VT_StringW:
                return SFwcscmp(mValue.pStringW, other.mValue.pStringW) == 0;
            case VT_Closure:
                return mValue.pData == other.mValue.pData && DataAux == other.DataAux;
            default:
                return mValue.pData == other.mValue.pData;
            }
        }
    }
}

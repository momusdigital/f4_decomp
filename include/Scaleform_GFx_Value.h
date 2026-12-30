// Scaleform_GFx_Value.h: Scaleform::GFx::Value (Scaleform GFx 4, class, 0x20): an ActionScript value in a movie
// Header wave, 10 Dec 2026 (requested by contributor #900310): written from the PC_PDB_2019 facts (credit: mathisto).
// The compiler's own layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset
// and the size, and ValueUnion is 8 bytes as in the PDB.
// ValueType's enumerators are the Scaleform SDK's (the 2019 PDB facts carry none); the ones the verified 0x1412bc7a0 uses
// are in its bytes: VT_Number 5, VT_String 6, VTC_ManagedBit 0x40, VTC_TypeMask 0x8f with VT_DisplayObject 10.
// Layout only. In the game Value's constructors, destructor and accessors are inline SDK code: write what they do the way
// the verified 0x1412bc7a0 does (a managed value, Type & VTC_ManagedBit, is released through
// pObjectInterface->ObjectRelease, Scaleform_GFx_Value_ObjectInterface_ObjectRelease). Movie is declared only: its bases (RefCountBase<Movie,327> and the
// polymorphic StateBag) are not shared yet.
// Flag-only under Q5: a private copy stays accepted (counted as Q5 debt); including this header is preferred.
#pragma once
#include "f4_common.h"

namespace Scaleform
{
    namespace GFx
    {
        class Movie;
        class MovieImpl;

        class Value
        {
        public:
            class ObjectInterface;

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
                VT_DisplayObject = 0x0a,
                VT_Closure = 0x0b,
                VTC_ManagedBit = 0x40,
                VTC_ConvertBit = 0x80,
                VTC_TypeMask = VTC_ConvertBit | 0x0f
            };

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ObjectInterface* pObjectInterface;   // 0x0
            ValueType Type;   // 0x8
            ValueUnion mValue;   // 0x10
            unsigned __int64 DataAux;   // 0x18
        };
    }
}

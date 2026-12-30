// Functions of shared/tesforms/objects/BGSMod_Property in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1402fbe60  shared/tesforms/objects/BGSMod_Property.cpp:197
// Tolerance inside which two float values count as the same value.
extern const float real_3a83126f;

namespace BGSMod
{
namespace Property
{
    class Mod
    {
    public:
        // The value the mod carries, read according to eType.
        union DATATYPE
        {
            int     iValue;     // 0x00 integer value
            float   fValue;     // 0x00 float value
            __int64 qwValue;    // 0x00 form id or other 64-bit value
            struct
            {
                int   iMin;     // 0x00
                float fMax;     // 0x04
            };
        };

        bool Compare(Mod const& arMod) const;

        DATATYPE     Data;          // 0x00
        unsigned int uiTarget : 11; // 0x08
        unsigned int eOp : 2;       // 0x08
        unsigned int eType : 3;     // 0x08
        short        sStep;         // 0x0c
    };

    // src: PC_PDB_2019 0x1402fbe60
    // True when the two mods differ: they must agree on operation, type, target
    // and step first, then the value is compared the way its type says.
    bool Mod::Compare(Mod const& arMod) const
    {
        bool bDifferent;
        if (eOp != arMod.eOp || eType != arMod.eType || uiTarget != arMod.uiTarget || sStep != arMod.sStep)
        {
            bDifferent = true;
        }
        else
        {
            bDifferent = false;
            switch (eType)
            {
            case 3:
            case 4:
                bDifferent = Data.qwValue != arMod.Data.qwValue;
                break;
            case 0:
            case 2:
            case 5:
                bDifferent = Data.iValue != arMod.Data.iValue;
                break;
            case 1:
            {
                // Two floats are the same while the larger minus the smaller
                // stays under the tolerance; further apart, they differ.
                float fOther = arMod.Data.fValue;
                float fThis = Data.fValue;
                bool bClose;
                if (fThis > fOther)
                    bClose = !(fThis - fOther >= real_3a83126f);
                else
                    bClose = !(fOther - fThis >= real_3a83126f);
                bDifferent = !bClose;
                break;
            }
            case 6:
                bDifferent = Data.iMin != arMod.Data.iMin || Data.fMax != arMod.Data.fMax;
                break;
            }
        }
        return bDifferent;
    }
}
}

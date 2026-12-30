// Functions of bsscript/BSScriptByteCode in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142789830  bsscript/BSScriptByteCode.cpp:665
namespace BSScript { namespace ByteCode {
class Argument {
public:
    int kType;
    char cValBuffer[8];
    bool operator==(Argument const& arOther) const;
};
// src: PC_PDB_2019 0x142789830
bool Argument::operator==(Argument const& arOther) const
{
    bool result = false;
    if (kType == arOther.kType)
    {
        switch (kType)
        {
        case 1:
        case 2:
        case 8:
            result = *(const long long*)cValBuffer == *(const long long*)arOther.cValBuffer;
            break;
        case 5:
            result = (*(const int*)cValBuffer != 0) == (*(const int*)arOther.cValBuffer != 0);
            break;
        case 3:
        case 6:
        case 7:
            result = *(const int*)cValBuffer == *(const int*)arOther.cValBuffer;
            break;
        case 0:
            result = true;
            break;
        case 4:
            result = *(const float*)cValBuffer == *(const float*)arOther.cValBuffer;
            break;
        }
    }
    return result;
}
}}

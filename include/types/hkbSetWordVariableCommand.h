// hkbSetWordVariableCommand: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "shared/hkbVariableValue.h"
#include "types/hkBool.h"
#include "types/hkStringPtr.h"
#include "types/hkVector4f.h"

class hkClass;
class hkbSetWordVariableCommand : public hkReferencedObject
{
public:
    virtual ~hkbSetWordVariableCommand();

    unsigned __int64 m_characterId;   // 0x10
    hkStringPtr m_variableName;   // 0x18
    hkbVariableValue m_value;   // 0x20
    hkVector4f m_quadValue;   // 0x30
    uint8_t m_type[0x1];   // hkEnum<enum hkbVariableInfo::VariableType,unsigned char>, 0x40
    hkBool m_global;   // 0x41

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x50

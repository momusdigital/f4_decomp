// hkbSetNodePropertyCommand: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "shared/hkbVariableValue.h"
#include "types/hkStringPtr.h"

class hkClass;

class hkbSetNodePropertyCommand : public hkReferencedObject
{
public:
    virtual ~hkbSetNodePropertyCommand();
    static const hkClass &staticClass();

    unsigned __int64 m_characterId;   // 0x10
    hkStringPtr m_nodeName;   // 0x18
    hkStringPtr m_propertyName;   // 0x20
    hkbVariableValue m_propertyValue;   // 0x28
    int m_padding;   // 0x2c
};   // 0x30

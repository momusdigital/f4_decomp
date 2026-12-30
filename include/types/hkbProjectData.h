// hkbProjectData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkVector4f.h"

class hkbProjectStringData;

class hkClass;
class hkbProjectData : public hkReferencedObject
{
public:
    virtual ~hkbProjectData();
    void setStringData(hkbProjectStringData *);

    hkVector4f m_worldUpWS;   // 0x10
    __declspec(align(8)) uint8_t m_stringData[0x8];   // hkRefPtr<hkbProjectStringData>, 0x20
    uint8_t m_defaultEventMode[0x1];   // hkEnum<enum hkbTransitionEffect::EventMode,signed char>, 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x30

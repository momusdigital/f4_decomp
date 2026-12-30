// hkbNamedRealEventPayload: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbNamedEventPayload.h"

class hkClass;

class hkbNamedRealEventPayload : public hkbNamedEventPayload
{
public:
    virtual ~hkbNamedRealEventPayload();
    static const hkClass &staticClass();

    float m_data;   // 0x18
};   // 0x20

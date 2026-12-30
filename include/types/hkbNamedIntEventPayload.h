// hkbNamedIntEventPayload: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbNamedEventPayload.h"

class hkClass;
class hkbNamedIntEventPayload : public hkbNamedEventPayload
{
public:
    virtual ~hkbNamedIntEventPayload();

    int m_data;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x20

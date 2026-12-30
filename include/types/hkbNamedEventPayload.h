// hkbNamedEventPayload: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"
#include "types/hkbEventPayload.h"

class hkClass;
class hkbNamedEventPayload : public hkbEventPayload
{
public:
    virtual ~hkbNamedEventPayload();

    hkStringPtr m_name;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x18

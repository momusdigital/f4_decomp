// hkPackedVector3: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkVector4d;
class hkVector4f;

class hkClass;
struct hkPackedVector3
{
public:
    void unpack(hkVector4d &) const;
    void unpack(hkVector4f &) const;

    short m_values[4];   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    void pack(const hkVector4d &);
    void pack(const hkVector4f &);
};   // 0x8

// hkInt64Vector4: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQuadUlong.h"

class hkVector4fComparison;
class hkInt64Vector4
{
public:
    void setComponent(int, __int64);
    void setUnsignedDiv(const hkInt64Vector4 &, const hkInt64Vector4 &);
    void setShiftLeft(const hkInt64Vector4 &, int);
    __int64 getComponent(int) const;

    hkQuadUlong m_quad;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void set(__int64, __int64, __int64, __int64);
    void setAbs(const hkInt64Vector4 &);
    void setFlipSign(const hkInt64Vector4 &, const hkVector4fComparison &);
};   // 0x20

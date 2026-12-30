// hkIntVector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/__m128i.h"

class hkVector4d;
class hkVector4dComparison;
class hkVector4f;
class hkVector4fComparison;

class hkIntVector
{
public:
    void setComponent(int, int);
    void storeAsFloat32BitRepresentation(hkVector4d &) const;
    void storeAsFloat32BitRepresentation(hkVector4f &) const;
    void setSubU32(const hkIntVector &, const hkIntVector &);
    void setMinS32(const hkIntVector &, const hkIntVector &);
    void setMergeHead8(const hkIntVector &, const hkIntVector &);
    void setSelect(const hkVector4dComparison &, const hkIntVector &, const hkIntVector &);
    void setSelect(const hkVector4fComparison &, const hkIntVector &, const hkIntVector &);

    __m128i m_quad;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void loadAsFloat32BitRepresentation(const hkVector4d &);
    void loadAsFloat32BitRepresentation(const hkVector4f &);
    void setAnd(const hkIntVector &, const hkIntVector &);
    void setAddSaturateU16(const hkIntVector &, const hkIntVector &);
    void setCombineHead8To16(const hkIntVector &, const hkIntVector &);
    void setPermuteU8(const hkIntVector &, const hkIntVector &, const hkIntVector &);
    void setPermuteU8(const hkIntVector &, const hkIntVector &);
};   // 0x10

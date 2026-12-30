// hkAabb: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkVector4f;

class hkAabb
{
public:
    void setFromPoint(const hkVector4f &);
    void includePoint(const hkVector4f &);
    void includeAabb(const hkAabb &);
    void setEmpty();
    void getCenter(hkVector4f &) const;
    void getCenter2(hkVector4f &) const;
    void getHalfExtents(hkVector4f &) const;
    void getExtents(hkVector4f &) const;

    hkVector4f m_min;   // 0x0
    hkVector4f m_max;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int overlapsUpdateSmallestNonExtraHitAabb(const hkAabb &, hkAabb &) const;
    bool isValid() const;
    bool isEmpty() const;
    unsigned int equals(const hkAabb &) const;
    void setIntersection(const hkAabb &, const hkAabb &);
};   // 0x20

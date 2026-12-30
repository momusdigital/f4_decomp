// hkAabb16.h: hkAabb16 (havok/common/base/types/geometry/aabb16/hkaabb16.h, struct, 0x10)
// Prep wave, 6 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// The verified sources that declared it privately agree with it. Flag-only under Q5: a private copy stays accepted
// (counted as Q5 debt); including this header is preferred. Data members only: static members and methods are left
// out (call a method you need through its FUN_<address> name).
#pragma once
#include "f4_common.h"

class hkVector4f;
class hkClass;
struct hkAabb16
{
    unsigned short m_min[3];   // 0x0
    unsigned short m_key;   // 0x6
    unsigned short m_max[3];   // 0x8
    unsigned short m_key1;   // 0xe

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void getKey(unsigned int &) const;
    void getKey(unsigned short &) const;
    void setEmpty();
    void setEndMarker();
    void set(const hkAabb16 &);
    bool isEmpty() const;
    bool isEqual(const hkAabb16 &) const;
    void setEmptyKeyUnchanged();
    bool isValid() const;
    unsigned int getMinXSortKey() const;
    unsigned int getMaxXSortKey() const;
    void getExtent(unsigned int *) const;
    unsigned int disjoint(const hkAabb16 &) const;
    unsigned int overlaps(const hkAabb16 &) const;
    void includePoint(unsigned int *);
    void includeAabb(const hkAabb16 &);
    void setExtents(const hkAabb16 *, int);
    void setExtentsOfCenters(const hkAabb16 *, int);
    unsigned int contains(const hkAabb16 &) const;
    unsigned int containsDontTouch(const hkAabb16 &) const;
    void getCenter(unsigned int *) const;
    void getCenter2(hkVector4f &) const;
    void getCenter2(unsigned int *) const;
    static unsigned int yzDisjoint(const hkAabb16 &, const hkAabb16 &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};

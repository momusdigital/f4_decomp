// Functions of Havok/behavior/behavior/classes/reflections/hkbProjectStringDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418e2470
struct __declspec(novtable) hkStringData : public hkReferencedObject {
    hkArray<hkStringPtr> m_a;
    hkArray<hkStringPtr> m_b;
    hkArray<hkStringPtr> m_c;
    hkArray<hkStringPtr> m_d;
    hkStringPtr m_s0;
    hkStringPtr m_s1;
    hkStringPtr m_s2;
    hkStringPtr m_s3;
    hkStringPtr m_s4;
    hkStringPtr m_s5;
    virtual ~hkStringData();
};

hkStringData::~hkStringData() {}

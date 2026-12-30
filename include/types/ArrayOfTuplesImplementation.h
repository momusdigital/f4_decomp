// ArrayOfTuplesImplementation: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDataArrayImpl.h"

class hkDataArrayImpl;
class hkDataClassImpl;
class hkDataWorldDict;

struct ArrayOfTuplesImplementation : public hkDataArrayImpl
{
public:
    virtual ~ArrayOfTuplesImplementation();
    void setImpl(hkDataArrayImpl *);
    virtual hkDataArrayImpl *swizzleObjectMember(const char *) const;
    virtual hkDataClassImpl *getClass() const;
    virtual hkDataArrayImpl *asArray(int) const;
    virtual void setArray(int, hkDataArrayImpl *);

    hkDataWorldDict *m_world;   // 0x10
    hkDataArrayImpl *m_impl;   // 0x18
    int m_tupleCount;   // 0x20
    ArrayOfTuplesImplementation *m_swizzle;   // 0x28
};   // 0x30

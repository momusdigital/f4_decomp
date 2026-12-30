// hkDisplayGeometryBuilder: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkReferencedObject;

class hkDisplayGeometryBuilder : public hkReferencedObject
{
public:
    virtual ~hkDisplayGeometryBuilder();
    virtual void buildDisplayGeometries();
    virtual void buildPartialDisplayGeometries();
    virtual hkReferencedObject *getInitialContinueData(const hkReferencedObject *);
};   // 0x10

// hkbDockingTarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkQsTransformf;

class hkbDockingTarget : public hkReferencedObject
{
public:
    virtual ~hkbDockingTarget();
    virtual void getDockedTransform(const hkQsTransformf &, float, float, hkQsTransformf &);
};   // 0x10

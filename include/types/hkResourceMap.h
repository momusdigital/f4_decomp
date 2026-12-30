// hkResourceMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;

class hkResourceMap
{
public:
    virtual void *findObjectByName(const char *, const hkClass **) const;
    virtual ~hkResourceMap();
};   // 0x8

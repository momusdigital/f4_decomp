// hkResourceBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkStringBuf;

class hkClass;
class hkResourceBase : public hkReferencedObject
{
public:
    // src: PC_PDB_2019
    enum Type
    {
        TYPE_RESOURCE,
        TYPE_CONTAINER,
    };

    virtual ~hkResourceBase();
    virtual int getType() const;
    virtual const char *getName(hkStringBuf &) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x10

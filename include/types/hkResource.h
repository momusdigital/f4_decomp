// hkResource: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkTypeInfoRegistry;

class hkResource : public hkReferencedObject
{
public:
    virtual ~hkResource();
    virtual const char *getName() const;
    virtual void callDestructors();
    virtual void getImportsExports();
    virtual void *getContentsPointer(const char *, const hkTypeInfoRegistry *) const;
    virtual const char *getContentsTypeName() const;
};   // 0x10

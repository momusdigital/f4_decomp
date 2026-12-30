// hkMeshShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hkMeshSection;

class hkMeshShape : public hkReferencedObject
{
public:
    virtual ~hkMeshShape();
    virtual int getNumSections() const;
    virtual void lockSection(int, unsigned char, hkMeshSection &) const;
    virtual void unlockSection(const hkMeshSection &) const;
    virtual const char *getName() const;
    virtual void setName(const char *);
};   // 0x10

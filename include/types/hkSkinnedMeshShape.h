// hkSkinnedMeshShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hkMeshBoneIndexMapping;

class hkClass;
class hkSkinnedMeshShape : public hkReferencedObject
{
public:
    virtual ~hkSkinnedMeshShape();
    virtual int getNumBoneSections() const;
    virtual void getBoneSection();
    virtual void getBoneSet();
    virtual void getBoneSetBones();
    virtual int getNumParts() const;
    virtual void getPart();
    virtual void dbgOut() const;
    virtual const char *getName() const;
    virtual void setName(const char *);
    virtual void addBoneSection();
    virtual void addPart();
    virtual void sortParts();
    virtual void addBoneSet();
    void computeBoneSectionMapping(int, hkMeshBoneIndexMapping &) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x10

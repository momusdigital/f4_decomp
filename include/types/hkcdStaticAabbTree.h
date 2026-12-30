// hkcdStaticAabbTree: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkAabb;
class hkcdDynamicAabbTree;

class hkcdStaticAabbTree : public hkReferencedObject
{
public:
    virtual ~hkcdStaticAabbTree();
    void buildFromDynamicTree(const hkcdDynamicAabbTree *);
    void queryAabb(const hkAabb &, void *) const;

    hkBool m_shouldDeleteTree;   // 0x10
    void *m_treePtr;   // 0x18
};   // 0x20

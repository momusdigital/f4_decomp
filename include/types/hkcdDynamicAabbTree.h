// hkcdDynamicAabbTree: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkAabb;
struct hkResult;
class hkVector4f;

class hkSimdFloat32;
class hkcdDynamicAabbTree : public hkReferencedObject
{
public:
    virtual ~hkcdDynamicAabbTree();
    unsigned int insert(const hkAabb &, unsigned int);
    unsigned int insertPoint(const hkVector4f &, unsigned int);
    unsigned int tryInsert(const hkAabb &, unsigned int, hkResult &);
    unsigned int tryInsertPoint(const hkVector4f &, unsigned int, hkResult &);
    void update(unsigned int, const hkAabb &);
    void remove(unsigned int);

    hkBool m_shouldDeleteTree;   // 0x10
    void *m_treePtr;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkResult reserveLeaves(int);
    hkResult rebuild();
    void clear();
    void queryAabb(const hkAabb &, void *) const;
    unsigned int getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, hkVector4f &) const;
    unsigned int getClosestPoint(const hkVector4f &, const hkSimdFloat32 &, void *, hkVector4f &) const;
};   // 0x20

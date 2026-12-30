// hknpExternMeshShapeData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkcdSimdTree.h"

struct hknpExternMeshShapeBuildContext;

struct hknpExternMeshShapeData : public hkReferencedObject
{
public:
    virtual ~hknpExternMeshShapeData();
    bool hasSimdTree() const;

    __declspec(align(8)) uint8_t m_aabbTree[0x30];   // hkcdStaticTree::DefaultTreeStorage6, 0x10
    hkcdSimdTree m_simdTree;   // 0x40
    hknpExternMeshShapeBuildContext *m_buildContext;   // 0x58
};   // 0x60

// BSNiTriShapeConstructor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"

class NiColorA;
class NiNode;
class NiPoint3;

class BSNiTriShapeConstructor
{
public:
    void AddTriangles(unsigned int, unsigned int, const NiPoint3 *, const NiColorA *, const unsigned short *);
    void AddTriangles(unsigned int, const NiPoint3 *, const NiColorA &);
    void Flush();

    NiPointer<NiNode> spParentNode;   // 0x0
    NiPoint3 *pVertexArray;   // 0x8
    NiColorA *pColorArray;   // 0x10
    unsigned short *pIndicesArray;   // 0x18
    unsigned int uiVertexCount;   // 0x20
    unsigned int uiIndicesCount;   // 0x24
};   // 0x28

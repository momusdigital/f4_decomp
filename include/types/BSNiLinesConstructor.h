// BSNiLinesConstructor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"

class NiColorA;
class NiNode;
class NiPoint3;

class BSNiLinesConstructor
{
public:
    void AddLine(const NiPoint3 &, const NiPoint3 &, const NiColorA &, const NiColorA &);
    void AddLine(const NiPoint3 &, const NiPoint3 &, const NiColorA &);
    void AddLines(const unsigned int, const NiPoint3 *, const NiColorA *, const unsigned char *);
    void Flush();

    unsigned int uiVertexCount;   // 0x0
    NiPoint3 *pVertexArray;   // 0x8
    NiColorA *pColorArray;   // 0x10
    unsigned char *pBoolArray;   // 0x18
    NiPointer<NiNode> spParentNode;   // 0x20
};   // 0x28

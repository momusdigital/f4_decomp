// BSLines: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSGeometry.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;

class BSLines : public BSGeometry
{
public:
    virtual ~BSLines();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSLines *, NiCloningProcess &);

    unsigned short usLineCount;   // 0x160
    unsigned short usVertexCount;   // 0x162
};   // 0x170

// BSLODMultiIndexTriShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSMultiIndexTriShape.h"

class NiCloningProcess;
class NiCullingProcess;
class NiObject;

class BSLODMultiIndexTriShape : public BSMultiIndexTriShape
{
public:
    virtual ~BSLODMultiIndexTriShape();
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSLODMultiIndexTriShape *, NiCloningProcess &);
    virtual void OnVisible(NiCullingProcess &);
    unsigned int GetNumPrimitivesAtLodMode(unsigned int, unsigned int) const;

    unsigned int uiNumPrimitivesA[3][2];   // 0x1f0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetRenderable(unsigned int, unsigned int, unsigned int, bool);
    unsigned int GetStartIndex(unsigned int, unsigned int) const;
};   // 0x210

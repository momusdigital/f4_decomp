// BSMeshLODTriShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSTriShape.h"

class NiCloningProcess;
class NiCullingProcess;
class NiObject;

class BSMeshLODTriShape : public BSTriShape
{
public:
    virtual ~BSMeshLODTriShape();
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();
    unsigned int GetStartIndex(unsigned int) const;
    bool GetRenderable(unsigned int, unsigned int, bool);
    unsigned int GetNumPrimitivesAtLodMode(unsigned int) const;
    virtual void OnVisible(NiCullingProcess &);

    unsigned int uiNumPrimitivesA[3];   // 0x170

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSMeshLODTriShape *, NiCloningProcess &);
    unsigned int QNumPrimitivesAtLevel(unsigned int) const;
};   // 0x180

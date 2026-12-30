// BSTriShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSGeometry.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSTriShape : public BSGeometry
{
public:
    virtual ~BSTriShape();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSTriShape *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
    static NiObject *CreateObject();

    unsigned int TriangleCount;   // 0x160
    unsigned short VertexCount;   // 0x164

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int QTriangleCount() const;
};   // 0x170

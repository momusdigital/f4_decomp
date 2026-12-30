// BSLODTriShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiTriShape.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSLODTriShape : public NiTriShape
{
public:
    virtual ~BSLODTriShape();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);
    bool GetRenderable(unsigned int, unsigned int, bool);
    unsigned int GetNumPrimitivesAtLodMode(unsigned int) const;

    unsigned int uiNumPrimitivesA[3];   // 0x150

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSLODTriShape *, NiCloningProcess &);
    static NiObject *CreateObject();
    unsigned int GetStartIndex(unsigned int) const;
};   // 0x160

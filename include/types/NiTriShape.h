// NiTriShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiTriBasedGeom.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class NiTriShape : public NiTriBasedGeom
{
public:
    virtual ~NiTriShape();
    virtual void CopyTo(NiTriShape *, NiCloningProcess &);
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void SaveBinary(NiStream &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(NiTriShape *, NiCloningProcess &);
    static NiObject *CreateObject();
};   // 0x150

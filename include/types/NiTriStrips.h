// NiTriStrips: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiTriBasedGeom.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class NiTriStrips : public NiTriBasedGeom
{
public:
    virtual ~NiTriStrips();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
};   // 0x150

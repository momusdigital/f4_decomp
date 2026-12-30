// NiShadeProperty: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiProperty.h"

class BSGeometry;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class NiShadeProperty : public NiProperty
{
public:
    virtual ~NiShadeProperty();
    virtual bool SetupGeometry(BSGeometry *);
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(NiShadeProperty *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    virtual int Type() const;
    static int GetType();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static NiObject *CreateObject();
};   // 0x28

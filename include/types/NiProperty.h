// NiProperty: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObjectNET.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiProperty : public NiObjectNET
{
public:
    virtual ~NiProperty();
    virtual int Type() const;
    virtual void Update(NiUpdateData &);
    virtual const NiRTTI *GetRTTI() const;
    void CopyMembers(NiProperty *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
};   // 0x28

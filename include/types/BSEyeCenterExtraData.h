// BSEyeCenterExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/NiFloatsExtraData.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSEyeCenterExtraData : public NiFloatsExtraData
{
public:
    virtual ~BSEyeCenterExtraData();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSEyeCenterExtraData *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    virtual bool KeepForExport() const;
};   // 0x28

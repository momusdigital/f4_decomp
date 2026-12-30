// BSNonUniformScaleExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"
#include "NiPoint3.h"

class BSFixedString;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class BSNonUniformScaleExtraData : public NiExtraData
{
public:
    virtual ~BSNonUniformScaleExtraData();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    void CopyMembers(BSNonUniformScaleExtraData *, NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    static const BSFixedString &QTag();

    NiPoint3 Scale;   // 0x18
};   // 0x28

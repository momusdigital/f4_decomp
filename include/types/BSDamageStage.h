// BSDamageStage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSRangeNode.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class BSDamageStage : public BSRangeNode
{
public:
    virtual ~BSDamageStage();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    virtual void UpdateDownwardPass(NiUpdateData &, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData &, unsigned int);
};   // 0x150

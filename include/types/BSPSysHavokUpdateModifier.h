// BSPSysHavokUpdateModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/NiPSysMeshUpdateModifier.h"

class NiCloningProcess;
class NiObject;
class NiPSysData;
class NiPSysRotationModifier;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysMeshUpdateModifier;
class BSPSysHavokUpdateModifier : public NiPSysMeshUpdateModifier
{
public:
    virtual ~BSPSysHavokUpdateModifier();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
    void SetCollisionObjectHandler(void *);
    virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *);

    void *pCollisionObjectHandler;   // BSPSysHavokUpdateModifier::ICollisionObjectHandler *, 0x48
    NiPointer<NiPSysRotationModifier> spRotationModifier;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSPSysHavokUpdateModifier *, NiCloningProcess &);
    void CopyUpdateModifier(NiPSysMeshUpdateModifier &);
};   // 0x58
